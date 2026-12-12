# AI Texture Module

The project is a standalone static library; it does not change the existing
solution or application. To use it, add AITextureModule.vcxproj to the host
solution, link its library, include AITextureModule.hpp, and register
MultiStation::AITextureModule through Engine::AddModule during application
setup. The application must already provide an initialized OpenGL context and
the existing engine, Application, Media, IOManager, ImGui, GLAD and Platform
libraries.

For example, in the host application's setup callback:

```cpp
#include <AITextureModule.hpp>

void MyApplication::SetUp(MultiStation::Engine& engine) noexcept {
    engine.AddModule<MultiStation::AITextureModule>();
}
```

In **AI Texture Assets**, enter a PNG, JPEG, BMP, TGA, PSD or GIF source path and
choose **Import image**. The import uses the engine exporter/compiler pipeline.
The asset stores decoded RGBA pixels; GIF uses the first decoded image. The
browser lists all records in the current asset repository and updates each
frame. AI texture records can be opened for painting; other types are listed
for inspection. OpenGL paints while dragging the right mouse button over the
texture. **Save changes** writes the modified pixels back to the asset file.

The **Project Scenes** panel reads scene records from the saved project file.
It defaults to ./Talos.proj, the current engine project path; enter another
path if needed. The list refreshes once per second and indicates whether each
scene is known to the scene manager. It represents the saved file, not unsaved
in-memory project changes. Creation requests not yet recorded are listed
separately. Scene operations are queued by the engine, so an accepted request
does not mean it has completed.

The current ECS scene activation path must also handle the case where there
was no previous active scene. This module does not modify the engine.

The mouse layer receives the application's main-window events. Detached ImGui
platform windows do not currently route their events through that layer, so keep
the texture viewport in the main application window.

The focused test project builds the current asset-manager source files into its
own intermediate directory and uses Debug x64 dependencies built under
Tests/Dependencies. Run
TexturePipelineTests.exe with a writable test-directory path as its argument.
The tests create a BMP, texture assets and a repository in that directory.

ThirdParty/stb_image.h is from nothings/stb commit
013ac3beddff3dbffafd5177e7972067cd2b5083. Its public-domain/MIT license is
included in the header.
