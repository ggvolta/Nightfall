<div align="center">

<picture>
  <source media="(prefers-color-scheme: light)" srcset="docs/logo-light.png">
  <img src="docs/logo-dark.png" width="600" alt="Nightfall">
</picture>

<br>

**A complete desktop for Windows, in one small program.**

Top bar, window tiling, search, file manager, task manager, terminal look and live wallpapers,<br>
all wearing the colors of your wallpaper.

[![Release](https://img.shields.io/github/v/release/ggvolta/Nightfall?style=flat-square&color=fea09c&labelColor=192126&label=release)](https://github.com/ggvolta/Nightfall/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/ggvolta/Nightfall/total?style=flat-square&color=e1b57e&labelColor=192126)](https://github.com/ggvolta/Nightfall/releases)
![Windows](https://img.shields.io/badge/Windows-10%20%7C%2011-e896c6?style=flat-square&labelColor=192126)
![C++17](https://img.shields.io/badge/C%2B%2B-17-a7d983?style=flat-square&labelColor=192126)
[![License](https://img.shields.io/badge/license-MIT-fad591?style=flat-square&labelColor=192126)](LICENSE)

### [Download for Windows](https://github.com/ggvolta/Nightfall/releases/latest/download/Nightfall-Setup.exe)

[Showcase](#showcase) · [Features](#features) · [Install](#install) · [Shortcuts](#shortcuts) · [FAQ](#faq) · [Build](#build-from-source)

<img src="docs/demo.webp" alt="The wallpaper changes, and the bar and windows take on its colors">

</div>

## Why Nightfall

A customized Windows desktop usually means five or six programs, each with its own settings, its own look and its own share of memory. Nightfall is one file that does all of it, looks like one thing, and can be switched off with a single shortcut.

- **One program.** A single 2.3 MB file. No administrator rights, no other downloads, no account.
- **Light.** The desktop part used 9 to 13 MB of RAM and under half a percent of the processor when measured on a real PC. Windows you open, such as Settings, add their own while they are open.
- **Matching.** Choose a wallpaper and the bar, menus, files, terminal and task manager take their colors from it.
- **Reversible.** `Ctrl+Alt+N` brings normal Windows back at any time, and uninstalling restores what was there before.

## Showcase

The same setup with four wallpapers. Nothing was changed by hand: **Match wallpaper** picks the colors.

<table>
<tr>
<td width="50%"><img src="docs/desktop-cozy.jpg" alt="Rainy forest shop with a dark green bar"></td>
<td width="50%"><img src="docs/desktop-ephemeral.jpg" alt="Snowy street at night with a warm brown bar"></td>
</tr>
<tr>
<td width="50%"><img src="docs/desktop-blade.jpg" alt="Red and black portrait with a deep red bar"></td>
<td width="50%"><img src="docs/desktop-darkest.jpg" alt="Cyberpunk city with a blue-black bar"></td>
</tr>
</table>

## Features

### Colors that follow your wallpaper

Works with any picture, video or Wallpaper Engine wallpaper. Text always stays readable, and red, yellow and green keep their meaning. Prefer a fixed look? Eight themes are built in, each with eight accent colors.

<img src="docs/themes.jpg" alt="Theme settings with Match wallpaper selected">

### Terminal

Windows Terminal gets the same colors, a clean prompt and a short welcome panel. Type `l` for a folder list with icons.

<img src="docs/terminal.jpg" alt="The terminal with its welcome panel">

Type `spec` to see everything about your PC on one screen. It shows no serial numbers or addresses.

<img src="docs/spec.jpg" alt="The spec command listing system, hardware and storage">

### Files

A fast file manager with tabs, instant search, previews, bulk rename, undo and pinned folders. It opens for `Win+E` and for folders, and copies finish safely even if you close the window.

<img src="docs/files.jpg" alt="The file manager">

### Task Manager

Opens with `Ctrl+Shift+Esc`. See what uses the processor, memory, disk and graphics card, end what is stuck, and choose what starts with Windows. Parts that Windows needs are protected.

<img src="docs/task-manager.jpg" alt="The performance page of the task manager">

### Wallpapers

Pictures, videos and Wallpaper Engine in one place. Live wallpapers pause in fullscreen games and rest while the PC is locked.

**The wallpapers in these pictures are not included.** Nightfall keeps the one you already have and matches its colors to it. The wallpapers that come with Windows are there to start with. Press <kbd>Alt</kbd> + <kbd>W</kbd> and choose **Add wallpapers** to add your own pictures and videos.

<img src="docs/wallpapers.jpg" alt="The wallpaper page in settings">

### Search, weather and menus

<table>
<tr>
<td width="33%"><img src="docs/search.jpg" alt="The search box"></td>
<td width="33%"><img src="docs/weather.jpg" alt="The weather panel"></td>
<td width="33%"><img src="docs/menu.jpg" alt="The desktop's right-click menu"></td>
</tr>
<tr>
<td valign="top"><b>Search</b><br>Apps, files and the web, with sums (<code>15% of 200</code>) and units (<code>10 km to miles</code>).</td>
<td valign="top"><b>Weather</b><br>Any city in the world. The clock can follow it too. No API key.</td>
<td valign="top"><b>Menus</b><br>Right-click menus in the same look, with your code editor when one is installed.</td>
</tr>
</table>

### And the rest

| | |
|---|---|
| **Window tiling** | A grid that respects each app's smallest size. Vertical, horizontal or single view, one click away. Drag to swap or resize. Nine workspaces. |
| **Top bar** | Apps, workspaces, clock, media, weather, CPU, RAM, GPU, battery and tray icons. |
| **Sound** | A volume slider for every app. |
| **Clipboard history** | The text you copied earlier. Kept in memory only, never written to disk. |
| **Games** | Fullscreen games are left alone, and the desktop stays one shortcut away. |
| **Safety** | Restarts itself after a crash, backs up its settings, and can go back one version. |

## Install

1. Download **[Nightfall-Setup.exe](https://github.com/ggvolta/Nightfall/releases/latest/download/Nightfall-Setup.exe)**.
2. Double-click it and choose **Yes**.
3. Press <kbd>Alt</kbd> + <kbd>W</kbd> to choose a wallpaper or add your own.

To update, run a newer version the same way. Your settings stay.

**Needs:** Windows 11, or Windows 10 version 1809 or newer, 64-bit.

> [!NOTE]
> Nightfall is not code-signed yet, so Windows may show "Windows protected your PC". Choose **More info**, then **Run anyway**. Every release lists the SHA-256 of its file so you can check your download. PCs with Smart App Control turned on block unsigned programs.

## Shortcuts

| Keys | Action |
|---|---|
| <kbd>Alt</kbd> + <kbd>Space</kbd> | Search |
| <kbd>Alt</kbd> + <kbd>E</kbd> | Files |
| <kbd>Alt</kbd> + <kbd>V</kbd> | Terminal |
| <kbd>Alt</kbd> + <kbd>W</kbd> | Wallpapers |
| <kbd>Alt</kbd> + <kbd>,</kbd> | Settings |
| <kbd>Alt</kbd> + <kbd>Shift</kbd> + <kbd>V</kbd> | Clipboard history |
| <kbd>Alt</kbd> + <kbd>D</kbd> | Switch between vertical, horizontal and single view |
| <kbd>Alt</kbd> + <kbd>Shift</kbd> + <kbd>1</kbd> to <kbd>9</kbd> | Send a window to a workspace |
| <kbd>Ctrl</kbd> + <kbd>Shift</kbd> + <kbd>Esc</kbd> | Task Manager |
| <kbd>Ctrl</kbd> + <kbd>Alt</kbd> + <kbd>D</kbd> | Show the desktop, also from inside a game |
| <kbd>Ctrl</kbd> + <kbd>Alt</kbd> + <kbd>N</kbd> | Back to normal Windows |
| <kbd>Ctrl</kbd> + <kbd>Alt</kbd> + <kbd>M</kbd> | Nightfall on again |

## FAQ

<details>
<summary><b>How do I remove it?</b></summary>
<br>
Windows Settings > Apps > Installed apps > Nightfall > Uninstall. The taskbar, File Explorer and your own terminal settings come back. Your files and wallpapers stay.
</details>

<details>
<summary><b>Are the wallpapers in the pictures included?</b></summary>
<br>
No. They belong to their creators, who are named under <a href="#credits">Credits</a>. Nightfall starts with the wallpaper you already use and the ones that come with Windows, and you add your own.
</details>

<details>
<summary><b>Do I need Wallpaper Engine?</b></summary>
<br>
No. Pictures and videos work without it. If you have it, its wallpapers appear in the picker by themselves.
</details>

<details>
<summary><b>What does it send over the internet?</b></summary>
<br>
Two things. The weather: the coordinates of the chosen city, or the city name you search for, go to Open-Meteo. And once a day it asks GitHub for the newest version number, which you can turn off in Settings > Help. Nothing is downloaded or installed by itself. There is no account, no tracking and no advertising. Settings stay in <code>%LOCALAPPDATA%\Nightfall</code>.
</details>

<details>
<summary><b>Does it work with more than one monitor?</b></summary>
<br>
The bar and tiling run on the main monitor. Windows on other monitors are left where you put them.
</details>

<details>
<summary><b>Can I keep the Windows taskbar or turn tiling off?</b></summary>
<br>
Yes. Both are switches: the taskbar in the bar's menu, tiling in Settings > Desktop.
</details>

## Build from source

Plain C++17 with Direct2D, no framework. [zig](https://ziglang.org/) is the only tool needed, on Linux, macOS or WSL:

```bash
pip install ziglang==0.17.1
ZIG="python3 -m ziglang" ./build.sh
```

`src/` holds the code and `res/` the fonts, icon and terminal script. Ideas and fixes are welcome, see [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits

- Weather by [Open-Meteo](https://open-meteo.com/) (CC BY 4.0).
- Fonts: [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono), [Nerd Fonts](https://github.com/ryanoasis/nerd-fonts) and [Monocraft](https://github.com/IdreesInc/Monocraft).
- Palettes: Catppuccin, Tokyo Night, Nord, Gruvbox, Dracula, Rosé Pine and Everforest.
- Wallpapers in the pictures, from the Wallpaper Engine workshop: *Cyberpunk World: The Darkest Hour* with artwork by Annibale Siconolfi, *Ephemeral*, *Eternal Blade - Sekiro* and *Cozy, LoFi Shop*. They belong to their creators and are not part of Nightfall or its license.

Some pictures show sample data. Details are in [THIRD-PARTY.md](THIRD-PARTY.md).

## License

[MIT](LICENSE) © 2026 [ggvolta](https://github.com/ggvolta)

<sub>Nightfall is an independent project, not affiliated with Microsoft, Wallpaper Engine or any other app shown here.</sub>
