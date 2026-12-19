# Vanguard

![Vanguard interface on the Code Engine background](docs/preview.png)

A changing illustration and four selectors sit beside the login form. The library leads to a detail screen with a circular ready indicator.

A standalone Windows interface built with Dear ImGui. Login, registration and launch states are simulated locally. Use fictional input only.

## Try it

1. Use **Login** with empty fields, or choose **Register** to try the extra field. **Tab** changes fields. Click the four bars in the artwork to switch themes.
2. Navigate the library with the wheel, scrollbar or arrow. Open a product and choose **Launch**. Hover over the running button to reveal **Stop**.
3. The globe opens a language selector while the interface stays in English. Use the gear and **Sign out** to return to the form.

## Build on Windows

Install **Visual Studio 2026** with **Desktop development with C++**, the x64 MSVC toolchain, and a Windows SDK. The project uses C++20 and DirectX 11.

Open [Vangaurd.sln](Vangaurd.sln), select **Release | x64** and press **Ctrl+F5**. The build writes to `bin/Release/Vangaurd.exe`.

To run the optional offline check, open PowerShell 7 in the repository root.

```powershell
.\build.ps1 -Test
```

Start reading the code in [framework/helpers/detail.cpp](framework/helpers/detail.cpp).

## Source layout

- [framework/gui.cpp](framework/gui.cpp) contains the main interface implementation. [framework/main.cpp](framework/main.cpp) hosts the Win32 application.
- [Widgets](framework/widgets) and [helpers](framework/helpers) implement the controls and drawing utilities. [Headers](framework/headers) expose their interfaces.
- [Data](framework/data) holds the resources. [Settings](framework/settings) includes the Visual Studio property sheet.
- [Dear ImGui](thirdparty/imgui) ships with its [license](thirdparty/imgui/LICENSE.txt).

## Design reference and rights

Based on [Custom ImGui Loader Interface Vangaurd](https://www.youtube.com/watch?v=_TGhTOMB5wg) by MothByte. The solution and executable retain the original spelling, Vangaurd.

This unofficial study grants no rights to the reference, artwork or trademarks. Check the separate license terms for Dear ImGui, fonts and other dependencies before redistribution.
