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
The asset stores decoded RGBA pixels; GIF uses the first decoded image. Choose a
directory and **Browse assets** to find matching repository-backed texture
assets there, or open one by UUID. The repository has no enumeration API, so
the browser scans only the directory entered. OpenGL paints while dragging the
right mouse button over the texture. **Save changes** writes the modified
pixels back to the asset file.

The mouse layer receives the application's main-window events. Detached ImGui
platform windows do not currently route their events through that layer, so keep
the texture viewport in the main application window.

The focused test project builds the current asset-manager source files into its
own intermediate directory and uses the existing Debug x64 libraries. Run
TexturePipelineTests.exe with a writable test-directory path as its argument.
The tests create a BMP, texture assets and a repository in that directory.

ThirdParty/stb_image.h is from nothings/stb commit
013ac3beddff3dbffafd5177e7972067cd2b5083. Its public-domain/MIT license is
included in the header.
