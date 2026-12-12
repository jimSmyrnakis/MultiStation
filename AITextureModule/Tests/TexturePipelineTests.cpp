#include "../Source/ImagePipeline.hpp"
#include "../Source/ProjectSceneReader.hpp"
#include <IO.hpp>
#include <cassert>
#include <cstring>

using namespace MultiStation;

int main(int argc, char** argv) {
    assert(argc == 2 || argc == 3);
    const std::string directory = argv[1];
    const std::string source = directory + "\\fixture.bmp";
    const std::string target = directory + "\\fixture.asst";
    // A 2x1 uncompressed BMP, pixels: red, green (BGR, padded to four bytes).
    const unsigned char bmp[] = {
        0x42,0x4d,0x3e,0,0,0,0,0,0,0,0x36,0,0,0,
        0x28,0,0,0,2,0,0,0,1,0,0,0,1,0,0x18,0,
        0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0xff,0,0xff,0,0,0
    };
    assert(IO::Create(source, true) == ErrorCode::SUCCESS);
    int fd = -1;
    assert(IO::Open(source, IO::Access::WRITE, fd) == ErrorCode::SUCCESS);
    uint32_t written = 0;
    assert(IO::Write(fd, const_cast<unsigned char*>(bmp), sizeof(bmp), written) == ErrorCode::SUCCESS);
    assert(written == sizeof(bmp));
    IO::Close(fd);

    AITextureExporter exporter;
    IExporter::Input input; input.source_path = source; input.ext = ".bmp";
    assert(exporter.CanExport(input));
    DAG<IExporter::Output> graph;
    assert(exporter.Export(input, graph) == ErrorCode::SUCCESS);
    auto levels = graph.GetLeafLevels();
    assert(levels.size() == 1 && levels[0].size() == 1);
    AITextureAsset asset;
    AITextureCompiler compiler;
    Compiler::Input compile; compile.data = levels[0][0].data; compile.asset = &asset;
    Compiler::Output output;
    assert(compiler.Compile(compile, output) == ErrorCode::SUCCESS);
    assert(asset.Width() == 2 && asset.Height() == 1);
    const std::vector<uint8_t> expected{255,0,0,255,0,255,0,255};
    assert(asset.Pixels() == expected);
    assert(asset.Save(target) == ErrorCode::SUCCESS);
    AITextureAsset restored;
    assert(restored.Load(target) == ErrorCode::SUCCESS);
    assert(restored.Width() == 2 && restored.Height() == 1 && restored.Pixels() == expected);
    assert(restored.SetPixels(1, 1, {1,2,3,4}));
    assert(restored.Save(target) == ErrorCode::SUCCESS);
    AITextureAsset edited;
    assert(edited.Load(target) == ErrorCode::SUCCESS);
    assert(edited.Width() == 1 && edited.Pixels() == std::vector<uint8_t>({1,2,3,4}));

    const std::string repository = directory + "\\pipeline-test.rep";
    UUID imported(0);
    {
        SerializeManager serializer;
        AssetRepository repo(serializer, repository);
        AssetManager manager(serializer, repo);
        AssetRecord other;
        other.uuid = UUID(42);
        other.type = "OtherAsset";
        other.path = "other.asset";
        other.access_state = AccessState::EDITABLE;
        AssetRecord existing;
        if (!repo.FindAssetBy(other.uuid, existing)) assert(repo.CreateAsset(other));
        manager.RegisterAsset<AITextureAsset>();
        assert(manager.RegisterExporter<AITextureExporter>());
        assert(manager.RegisterCompiler<AITextureCompiler>());
        assert(manager.Build(source) == ErrorCode::SUCCESS);
        SourceRecord sourceRecord;
        assert(manager.GetRepo().FindSourceByPath(source, sourceRecord));
        assert(manager.GetRepo().FindAssetUUIDBy(sourceRecord.uuid, "image", imported));
        bool listed = false, listedOther = false;
        for (const UUID& id : manager.GetRepo().FindAllAssets()) {
            if (id == imported) listed = true;
            if (id == other.uuid) listedOther = true;
        }
        assert(listed && listedOther);
        auto* importedAsset = dynamic_cast<AITextureAsset*>(manager.Get(imported).Get());
        assert(importedAsset && importedAsset->Pixels() == expected);
        assert(manager.Unload(imported) == ErrorCode::SUCCESS);
        assert(manager.Load(imported) == ErrorCode::SUCCESS);
        auto* reloaded = dynamic_cast<AITextureAsset*>(manager.Get(imported).Get());
        assert(reloaded && reloaded->Pixels() == expected);
        assert(manager.Unload(imported) == ErrorCode::SUCCESS);
    }
    {
        SerializeManager serializer;
        AssetRepository repo(serializer, repository);
        AssetManager manager(serializer, repo);
        manager.RegisterAsset<AITextureAsset>();
        assert(manager.Load(imported) == ErrorCode::SUCCESS);
        auto* reloaded = dynamic_cast<AITextureAsset*>(manager.Get(imported).Get());
        assert(reloaded && reloaded->Pixels() == expected);
        assert(manager.Unload(imported) == ErrorCode::SUCCESS);
    }
    {
        SerializeManager serializer;
        const std::string path = directory + "\\scene-reader-test.proj";
        Project project(path);
        SceneRecord one{}; one.sceneID = UUID(123); one.path = "first.scene"; one.loaded = true;
        SceneRecord two{}; two.sceneID = UUID(456); two.path = "second.scene"; two.loaded = false;
        project.AddScene(one); project.AddScene(two);
        assert(project.Save(serializer) == ErrorCode::SUCCESS);
        std::vector<SceneRecord> scenes;
        std::string error;
        assert(ReadProjectScenes(path, scenes, error));
        assert(scenes.size() == 2);
        assert(scenes[0].sceneID == one.sceneID && scenes[0].path == one.path && scenes[0].loaded);
        assert(scenes[1].sceneID == two.sceneID && scenes[1].path == two.path && !scenes[1].loaded);
        assert(!ReadProjectScenes(directory + "\\missing.proj", scenes, error));
        assert(scenes.size() == 2); // Failed refresh does not replace the last snapshot.
    }
    if (argc == 3) {
        std::vector<SceneRecord> scenes;
        std::string error;
        assert(ReadProjectScenes(argv[2], scenes, error));
        assert(!scenes.empty());
    }
}
