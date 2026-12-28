# Nightfall

A whole desktop setup for Windows in one small program: a slim top bar, window tiling, search, a file manager, a task manager, a terminal look and live wallpapers. One file, no administrator rights, nothing else to install.

![Nightfall with the file manager and settings side by side](docs/desktop.png)

## Download

**[Download Nightfall-Setup.exe](https://github.com/ggvolta/Nightfall/releases/latest/download/Nightfall-Setup.exe)**, then double-click it.

Works on Windows 11, and on Windows 10 version 1809 or newer (64-bit).

> The program is not signed yet, so Windows may say "Windows protected your PC". Choose **More info**, then **Run anyway**. On PCs where Smart App Control is on, Windows blocks unsigned programs.

## What it does

- **Top bar** with apps, workspaces, clock, weather, media, CPU, RAM, GPU, battery and the tray icons.
- **Window tiling** in a grid that respects each app's smallest size. Drag to swap or resize.
- **Search** for apps, files and the web, with sums (`15% of 200`) and units (`10 km to miles`).
- **Files**, a fast file manager with tabs, previews, bulk rename and instant search.
- **Task Manager** in the same look: apps, performance and startup programs.
- **Wallpapers**, still and live, including Wallpaper Engine. Live ones pause in fullscreen games.
- **Match wallpaper**: the colors of everything follow the picture you choose. Eight fixed themes too.
- **Terminal look** for Windows Terminal, with `spec` to show your PC's details.
- **Weather** for any city, from Open-Meteo. No account or key.
- **Safe**: it restarts itself after a crash, backs up its settings, and can go back one version.

It is made to stay light. On one test PC the desktop part used about 13 MB of RAM and 0.2% of the processor; open windows such as Settings add their own.

## Keys

| Key | Does |
|---|---|
| Alt+Space | Search |
| Alt+E | Files |
| Alt+V | Terminal |
| Alt+W | Wallpapers |
| Alt+, | Settings |
| Alt+Shift+V | Clipboard history |
| Alt+Shift+1..9 | Send a window to a workspace |
| Ctrl+Shift+Esc | Task Manager |
| Ctrl+Alt+D | Show the desktop, also from a game |
| Ctrl+Alt+N / Ctrl+Alt+M | Normal Windows / Nightfall again |

Right-click the desktop for everything else.

## Remove it

Windows Settings > Apps > Installed apps > Nightfall > Uninstall. The normal taskbar, File Explorer and your own terminal settings come back. Your files and wallpapers stay.

## Privacy

No account, no tracking. Nightfall goes online only for the weather: it sends the city's coordinates, or the city name you search for, to Open-Meteo. Web searches open in your own browser. Settings stay in `%LOCALAPPDATA%\Nightfall`.

## Build it yourself

The program is plain C++17 and builds with [zig](https://ziglang.org/) 0.17.1 alone, from Linux, macOS or WSL:

```bash
pip install ziglang==0.17.1      # or install zig from ziglang.org
ZIG="python3 -m ziglang" ./build.sh
```

`src/` holds the code, `res/` the fonts, icon and terminal script.

## License

[MIT](LICENSE). Fonts and other parts by others are listed in [THIRD-PARTY.md](THIRD-PARTY.md).
