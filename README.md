<div align="center">

<img src="assets/logo/overheat-256.png" width="128" height="128" alt="Overheat logo">

# Overheat

**A code editor that runs hot and feels instant.**<br>
Sublime-class speed, VS Code-class features, drawn entirely on the GPU with Vulkan.

[![Release](https://img.shields.io/github/v/release/catalincd/Overheat?style=flat-square&color=ff6a00&label=release)](https://github.com/catalincd/Overheat/releases/latest)
![C++20](https://img.shields.io/badge/C%2B%2B-20-ff8a00?style=flat-square&logo=cplusplus&logoColor=white)
![Vulkan](https://img.shields.io/badge/Vulkan-1.2-ffb13d?style=flat-square&logo=vulkan&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-x86__64-1f2026?style=flat-square&logo=linux&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-10%20%7C%2011-1f2026?style=flat-square&logo=windows&logoColor=white)
[![License](https://img.shields.io/badge/license-Apache--2.0-1f2026?style=flat-square)](LICENSE)

[Download](#-download) · [Features](#-features) · [Shortcuts](#%EF%B8%8F-keyboard-shortcuts) · [Build](#-building-from-source) · [Configure](#-configuration) · [Roadmap](TODO.md)

<br>

<img src="docs/screenshots/themes.webp" alt="Slideshow: Overheat with C, C++ and Rust files in twelve themes (Overheat Dark, Gruvbox Dark, Cyberpunk Neon, Tokyo Night, Catppuccin Mocha, Dracula, One Dark Pro, Nord, GitHub Light, Gruvbox Light, Solarized Light, Overheat Light)">

<sub>C, C++ and Rust in twelve of the built-in themes</sub>

</div>

<br>

## 🔥 Why Overheat

- **Sub-millisecond frames.** The whole UI (text, panels, squiggles, rounded corners) is a single
  stream of instanced quads in a GPU buffer, drawn in one call per frame. Typical frames take
  **~0.2 ms**; first paint is **~30 ms**.
- **Idle means idle.** The event loop sleeps until something changes and paces animation to your
  display's refresh rate. No busy loops, no wasted watts.
- **Everything you reach for daily.** Language servers, Git, a real terminal, Remote-SSH,
  multi-cursor editing, split editors and an AI chat, all in one ~6 MB binary.

<table>
<tr>
<td width="50%"><img src="docs/screenshots/light-split.png" alt="Overheat Light theme with split editors"></td>
<td width="50%"><img src="docs/screenshots/settings.png" alt="Settings page"></td>
</tr>
<tr>
<td align="center"><sub>Overheat Light · split editors · breadcrumbs</sub></td>
<td align="center"><sub>Settings page with live toggles</sub></td>
</tr>
</table>

## ✨ Features

<table>
<tr>
<td valign="top" width="33%">

### ✍️ Editing
- Multi-cursor: <kbd>Ctrl</kbd>+<kbd>D</kbd>, <kbd>Alt</kbd>+click, <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>↑</kbd>/<kbd>↓</kbd>
- 4coder-style <kbd>Ctrl</kbd>/<kbd>Alt</kbd>+arrow motion (words, camelCase parts, blank lines)
- Syntax-aware selection: expand / shrink to the enclosing tree-sitter node, hop between siblings
- Auto-closing brackets and quotes
- Bracket matching, indent guides
- 4coder-style structure: brackets coloured by depth, tinted scopes around the cursor,
  underlined occurrences of the identifier under the cursor, highlighted jump lines
- 4coder-style structural indentation (C, C++, Rust; brace depth elsewhere): reindent a
  selection or file, re-indent on every edit, or *virtual whitespace* (experimental)
- Word wrap (<kbd>Alt</kbd>+<kbd>Z</kbd>)
- Move, duplicate and delete lines, toggle comments
- Find and replace, find in files
- Piece-table buffer with fast undo; opens 10+ MB files

</td>
<td valign="top" width="33%">

### 🧠 Code intelligence
- tree-sitter highlighting (C, C++, Rust)
- Language Server Protocol (clangd, rust-analyzer): diagnostics, completion
- Hover tooltips with markdown and highlighted code; Ctrl+click go to definition
- Peek definition and Find All References inline; declaration, type definition, implementations
- Rename across files, document / workspace symbols, switch header/source, inlay hints
- Back / forward navigation history
- Debugger over DAP for C, C++ and Rust (gdb, lldb-dap, CodeLLDB): breakpoints, stepping,
  variables, watch, call stack, inline values, break on Rust panics
- Quick fixes and code actions (<kbd>Ctrl</kbd>+<kbd>.</kbd>) from the server and from rustc/clippy
  suggestions; Format Document (<kbd>Shift</kbd>+<kbd>Alt</kbd>+<kbd>F</kbd>) and format on save
  (clang-format / rustfmt through clangd / rust-analyzer)
- clang-tidy findings through clangd (add a `.clang-tidy`)
- Breadcrumbs with the enclosing class and function
- Minimap with a viewport you can drag
- Squiggly underlines drawn by the shader

</td>
<td valign="top" width="33%">

### 🌿 Git
- Gutter markers for added, changed and deleted lines
- Source Control panel: stage, unstage, commit
- Branches with ahead/behind counts, checkout and create
- Inline blame on the cursor line
- Explorer colours from `git status`

</td>
</tr>
<tr>
<td valign="top">

### 🖥️ Workbench
- Integrated terminal (PTY on Linux, ConPTY on Windows); <kbd>Ctrl</kbd>+click any
  `file:line:col`, `file(line,col)` or rustc `--> file:line:col` to open it
- Build tasks: CMake (with presets), Make and Cargo detected, plus `.overheat/tasks.toml` and
  `.vscode/tasks.json`. <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>B</kbd> builds, output runs in a
  task terminal, and gcc/clang, MSVC, CMake and rustc errors land in the Problems panel and as
  squiggles
- Problems panel: language-server and build problems for all files, grouped by file, with a
  filter and severity toggles; <kbd>F8</kbd> / <kbd>Shift</kbd>+<kbd>F8</kbd> step through them
- Split editors (<kbd>Ctrl</kbd>+<kbd>\\</kbd>), draggable tabs
- <kbd>Ctrl</kbd>+<kbd>Tab</kbd> through recent files
- Command Center: a search box above the tabs showing `file — workspace`; click it for
  Quick Open (recently opened files first), or type `>` for the Command Palette
- Status bar with clickable items: remote host, branch, sync/pull/push, problems,
  background tasks, cursor position, indentation, encoding, line endings (convert),
  language mode, language server state and notifications. Right-click it to hide items
- Panels you can resize, and your session restored on start
- Workspaces: named sets of local or Remote-SSH folders with their tabs, splits and
  panels. Never opened on their own; switch with <kbd>Ctrl</kbd>+<kbd>R</kbd>
- Open files reload when they change on disk

</td>
<td valign="top">

### 🌐 Remote-SSH
- Works like VS Code's Remote-SSH: pick a host from `~/.ssh/config`
- Host keys checked against `known_hosts`
- Logs in with ssh-agent, key files or a password
- Browse, edit and save over SFTP (saves are atomic)
- Remote terminal and remote search
- Remote monitor, like MobaXterm: live CPU, RAM, disk, network, load and uptime
  above the status bar; click it for per-core CPU, memory, filesystems and top processes

</td>
<td valign="top">

### 🎨 Look and feel
- Overheat Dark and Light themes, plus your own TOML themes
- Overheat's own file-type icons in the explorer, tabs, Quick Open and breadcrumbs (or minimal ones, or none)
- Ten bundled coding fonts (Fira Code, Cascadia Code, Iosevka, Maple Mono, Monaspace, ...) or any installed monospace font, with ligatures
- Text zoom with <kbd>Ctrl</kbd>+<kbd>+</kbd>/<kbd>-</kbd>/wheel
- Quick, subtle animations (or none): Neovide-style cursor smear that flies between splits and into
  the terminal, spring-based smooth scrolling, optional cursor particles (railgun, pixiedust, ripple, ...)
- Pet foxes (opt-in, View: Toggle Pets): a mother fox and up to two kits live in a thin strip under
  the editor. They walk, run when you type fast, chase each other, mouse-pounce on a ball, hop when
  clicked or when a build succeeds, and curl up asleep when you stop (then they cost no frames)
- Settings page and keyboard-shortcut editor
- Draft AI chat (any OpenAI-compatible endpoint)

</td>
</tr>
</table>

<div align="center">
<img src="docs/screenshots/font-picker.png" width="560" alt="Font family picker with live preview">
<br><sub>Pick any installed monospace font; the editor previews it live</sub>
</div>

## 📦 Download

Grab the latest build from **[Releases](https://github.com/catalincd/Overheat/releases/latest)**.

| Platform | Package | Install |
|---|---|---|
| **Windows 10/11** | `Overheat-<ver>-win64-setup.exe` | Run the installer. It can add Start menu and desktop shortcuts, "Open with Overheat" in Explorer, and PATH |
| | `Overheat-<ver>-win64-portable.zip` | Unzip anywhere and run `overheat.exe`; settings stay in `Overheat\data` (portable mode) |
| **Linux (any distro)** | `Overheat-<ver>-x86_64.AppImage` | `chmod +x Overheat-*.AppImage && ./Overheat-*.AppImage` |
| | `overheat-<ver>-linux-x86_64.tar.gz` | Extract, then `./install.sh` (to `~/.local`) or `sudo ./install.sh` (to `/usr/local`) |
| **Debian / Ubuntu** | `overheat_<ver>_amd64.deb` | `sudo apt install ./overheat_*_amd64.deb` |
| **Arch Linux** | `overheat-<ver>-1-x86_64.pkg.tar.zst` | `sudo pacman -U overheat-*.pkg.tar.zst` |

> [!NOTE]
> **Requirements:** a GPU with a Vulkan 1.2 driver, x86-64-v2 CPU (2009+).
> The prebuilt Linux AppImage, tarball and .deb are built on Ubuntu 24.04 and need
> **glibc 2.38 or newer** (Ubuntu 24.04+, Debian 13+, Fedora 39+, any rolling distro). For
> older systems, see [Docker builds](docs/BUILDING.md#docker--podman).

## ⌨️ Keyboard shortcuts

<details>
<summary><b>Show all shortcuts</b> (every binding can be changed in the shortcut editor)</summary>

<br>

| Files & navigation | | Editing | |
|---|---|---|---|
| Quick Open | <kbd>Ctrl</kbd>+<kbd>P</kbd> | Add next match to selection | <kbd>Ctrl</kbd>+<kbd>D</kbd> |
| Open workspace (recent) | <kbd>Ctrl</kbd>+<kbd>R</kbd> | | |
| Command Palette | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd> | Add cursor above / below | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> |
| Switch editor (recent) | <kbd>Ctrl</kbd>+<kbd>Tab</kbd> | Move line up / down | <kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> |
| Next / previous tab | <kbd>Ctrl</kbd>+<kbd>PgDn</kbd> / <kbd>PgUp</kbd> | Duplicate line | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd> |
| Go to line | <kbd>Ctrl</kbd>+<kbd>G</kbd> | Delete line | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>K</kbd> |
| Go to definition | <kbd>F12</kbd> or <kbd>Ctrl</kbd>+click | Toggle comment | <kbd>Ctrl</kbd>+<kbd>/</kbd> |
| Next / previous problem | <kbd>F8</kbd> / <kbd>Shift</kbd>+<kbd>F8</kbd> | Quick fix (code actions) | <kbd>Ctrl</kbd>+<kbd>.</kbd> |
| Run build task | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>B</kbd> | Format document | <kbd>Shift</kbd>+<kbd>Alt</kbd>+<kbd>F</kbd> |
| Run program (run task) | <kbd>Ctrl</kbd>+<kbd>F5</kbd> | Terminate task | <kbd>Ctrl</kbd>+<kbd>Break</kbd> |
| Rename symbol | <kbd>F2</kbd> | | |
| Find / Replace | <kbd>Ctrl</kbd>+<kbd>F</kbd> / <kbd>Ctrl</kbd>+<kbd>H</kbd> | Select line | <kbd>Ctrl</kbd>+<kbd>L</kbd> |
| Find in files | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>F</kbd> | Trigger suggestions | <kbd>Ctrl</kbd>+<kbd>Space</kbd> |
| Save / Save As | <kbd>Ctrl</kbd>+<kbd>S</kbd> / <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>S</kbd> | Undo / Redo | <kbd>Ctrl</kbd>+<kbd>Z</kbd> / <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Z</kbd> |
| | | Reindent selection / file | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>I</kbd> / <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Alt</kbd>+<kbd>I</kbd> |

| View | | | |
|---|---|---|---|
| Toggle terminal | <kbd>Ctrl</kbd>+<kbd>`</kbd> | Split editor | <kbd>Ctrl</kbd>+<kbd>\\</kbd> |
| Toggle sidebar | <kbd>Ctrl</kbd>+<kbd>B</kbd> | Focus left / right group | <kbd>Ctrl</kbd>+<kbd>1</kbd> / <kbd>2</kbd> |
| Explorer | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>E</kbd> | Word wrap | <kbd>Alt</kbd>+<kbd>Z</kbd> |
| Source Control | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>G</kbd> | Zoom in / out / reset | <kbd>Ctrl</kbd>+<kbd>+</kbd> / <kbd>-</kbd> / <kbd>0</kbd> |
| AI chat | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>I</kbd> | Color theme | <kbd>Ctrl</kbd>+<kbd>K</kbd> <kbd>Ctrl</kbd>+<kbd>T</kbd> |
| Settings | <kbd>Ctrl</kbd>+<kbd>,</kbd> | Fullscreen (when not debugging) | <kbd>F11</kbd> |
| Problems | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>M</kbd> | Open file:line in terminal output | <kbd>Ctrl</kbd>+click |

| Debugging | | | |
|---|---|---|---|
| Start / continue | <kbd>F5</kbd> | Toggle breakpoint | <kbd>F9</kbd> |
| Step over | <kbd>F10</kbd> | Stop | <kbd>Shift</kbd>+<kbd>F5</kbd> |
| Step into | <kbd>F11</kbd> | Restart | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>F5</kbd> |
| Step out | <kbd>Shift</kbd>+<kbd>F11</kbd> | Pause | <kbd>F6</kbd> |
| Debug Console | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Y</kbd> | | |

| Code navigation (language server) | | | |
|---|---|---|---|
| Peek definition | <kbd>Alt</kbd>+<kbd>F12</kbd> | Show hover | <kbd>Ctrl</kbd>+<kbd>K</kbd> <kbd>Ctrl</kbd>+<kbd>I</kbd> (or rest the mouse) |
| Find all references (peek) | <kbd>Shift</kbd>+<kbd>F12</kbd> | Go to symbol in editor | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>O</kbd> |
| Go to implementations | <kbd>Ctrl</kbd>+<kbd>F12</kbd> | Go to symbol in workspace | <kbd>Ctrl</kbd>+<kbd>T</kbd> |
| Go back / forward | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>-</kbd> / <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>-</kbd> | Switch header/source (C/C++) | <kbd>Alt</kbd>+<kbd>O</kbd> |

In the peek view, <kbd>↑</kbd> / <kbd>↓</kbd> pick a location, <kbd>Enter</kbd> or a double click opens it
and <kbd>Esc</kbd> closes it. *Go to Declaration*, *Go to Type Definition* and *View: Toggle Inlay
Hints* are in the Command Palette. The `"vscode"` preset also binds Go back / forward to
<kbd>Alt</kbd>+<kbd>←</kbd> / <kbd>→</kbd> (the Overheat preset uses those for subword motion).

Cursor motion follows the **keymap preset** (`keymap` in `settings.toml`, or *Keymap* in Settings).
Add <kbd>Shift</kbd> to any motion to extend the selection; every cursor moves on its own.

| Cursor & selection | `"overheat"` (default, 4coder) | `"vscode"` |
|---|---|---|
| Word left / right | <kbd>Ctrl</kbd>+<kbd>←</kbd> / <kbd>→</kbd> (letters, digits, `_`; whitespace-separated in plain text) | <kbd>Ctrl</kbd>+<kbd>←</kbd> / <kbd>→</kbd> |
| camelCase / snake_case part | <kbd>Alt</kbd>+<kbd>←</kbd> / <kbd>→</kbd> | |
| Whole token (`foo.bar()`) | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>←</kbd> / <kbd>→</kbd> | |
| Previous / next blank line | <kbd>Ctrl</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> | |
| Move line up / down | <kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> | <kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> |
| Add cursor above / below | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> |
| Expand / shrink selection (syntax) | <kbd>Alt</kbd>+<kbd>Shift</kbd>+<kbd>↑</kbd> / <kbd>↓</kbd> | <kbd>Shift</kbd>+<kbd>Alt</kbd>+<kbd>→</kbd> / <kbd>←</kbd> |
| Select next / previous sibling node | <kbd>Alt</kbd>+<kbd>N</kbd> / <kbd>P</kbd> | <kbd>Alt</kbd>+<kbd>N</kbd> / <kbd>P</kbd> |

</details>

## 🐞 Debugging

Press <kbd>F5</kbd>. Overheat builds the program, starts it under a debug adapter and stops at
your breakpoints. C, C++ and Rust use **gdb's built-in DAP server** (`gdb -i dap`, gdb 14 or newer);
**lldb-dap** and **CodeLLDB** can be chosen per configuration.

- **Breakpoints:** click the lane left of the line numbers or press <kbd>F9</kbd>. Right-click the
  gutter (or run *Debug: Add Conditional Breakpoint / Add Logpoint / Add Hit Count Breakpoint*) for
  conditions (`i == 3`), hit counts (`>= 5`) and logpoints (`i = {i}`). Breakpoints follow your
  edits, persist per project, and show hollow while the adapter cannot bind them. *Debug: Add
  Function Breakpoint* breaks on a function by name.
- **Run and Debug view** (activity bar, bug icon): the configuration picker, **Variables**
  (expand structs, vectors, maps; registers on demand), **Watch**, **Call Stack** (threads and
  frames; click a frame to inspect it) and **Breakpoints** (enable/disable, exception options:
  C++ throw/catch and **Rust panics**, on by default in Cargo projects).
- **Debug Console** (bottom panel): program output and a REPL that evaluates in the selected
  frame. With gdb, `-exec <command>` runs a gdb command (`-exec info frame`).
- **Inline values:** while paused, the values of locals and arguments appear at the end of the
  lines of the current function, as in VS Code and Zed.
- **Pretty printers:** libstdc++ containers (`std::vector`, `std::map`, `std::string`) and Rust's
  `Vec`, `String`, `Option`, `HashMap` print as values. Rust runs gdb with the toolchain's printers,
  like `rust-gdb`, and *Step Into* skips over `core`/`alloc`/`std` glue.

**Where configurations come from** (picker order): `.overheat/launch.toml`, then an imported
`.vscode/launch.json` (`cppdbg`, `cppvsdbg`, `lldb`, `lldb-dap`, `gdb` types), then auto-detected
targets: Cargo binaries (`cargo metadata`, built with `cargo build`) and the executables of a
configured CMake build directory (`build*/`, `cmake-build-*/`, `out/build/*`; built with
`cmake --build <dir> --target <name>`). *Debug: Open launch.toml* writes a starter file from the
detected targets.

```toml
# .overheat/launch.toml
[[configurations]]
name = "server"
program = "${workspaceFolder}/build/server"   # relative paths are relative to the project
args = ["--port", "8080"]
cwd = "${workspaceFolder}"
env = { RUST_LOG = "debug" }                    # added to the inherited environment
stopAtEntry = false                             # stop at the start of main
adapter = "gdb"                                 # gdb | rust-gdb | lldb-dap | codelldb | /path/to/adapter
build = "cmake --build build --target server"  # optional, runs before every launch

[[configurations]]
name = "attach"
request = "attach"
program = "${workspaceFolder}/build/server"
pid = 0                                         # 0 asks for a process id
```

Variables: `${workspaceFolder}`, `${workspaceFolderBasename}`, `${file}`, `${fileDirname}`,
`${fileBasenameNoExtension}`, `${userHome}`, `${env:NAME}`. Debugging runs on the local machine
(not over Remote-SSH yet).

## 🛠 Building from source

Quick start on Arch Linux:

```bash
sudo pacman -S --needed base-devel cmake ninja shaderc glm vulkan-headers vulkan-icd-loader \
                        sdl3 freetype2 harfbuzz fontconfig libgit2 libssh2
git clone https://github.com/catalincd/Overheat && cd Overheat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/overheat .
```

tree-sitter and its grammars are vendored, and shaders are compiled and embedded at build time,
so the binary has no runtime data files.

| Goal | Command | Output in `dist/` |
|---|---|---|
| Windows installer + portable zip (cross-compiled on Linux) | `packaging/windows/build.sh` | `*-win64-setup.exe`, `*-win64-portable.zip` |
| Self-contained Linux packages | `packaging/linux/build.sh` | `.AppImage`, `.tar.gz`, `.deb` |
| Arch package | `packaging/arch/build.sh` | `.pkg.tar.zst` |

### 🐳 With Docker or Podman

No toolchain on the host? Build every package in a container:

```bash
docker/build.sh linux     # Ubuntu 24.04 image → AppImage, .tar.gz, .deb (glibc ≥ 2.38)
docker/build.sh windows   # Arch + MinGW-w64 + Wine → setup.exe, portable zip
docker/build.sh arch      # Arch → .pkg.tar.zst
docker/build.sh all       # all of the above
docker/build.sh shell     # a shell in the build environment
```

See **[docs/BUILDING.md](docs/BUILDING.md)** for other distros, the Windows toolchain and
the container details.

## ⚙️ Configuration

Settings live in `~/.config/overheat/` (Linux) or `%APPDATA%\Overheat\` (Windows), or in a `data` folder next to the executable when a `portable.txt` file sits beside it (portable mode; the Windows zip ships one). The settings page
(<kbd>Ctrl</kbd>+<kbd>,</kbd>) edits them for you; the files are plain text:

```toml
# settings.toml
theme = "Overheat Dark"
font_family = "JetBrainsMono Nerd Font Mono"
font_size = 15
ligatures = true
word_wrap = false
minimap = true
animations = true                    # master switch for everything below
cursor_animation = "smear"           # smear | glide | none
cursor_animation_ms = 150            # jump settle time; cursor_short_animation_ms = 40 for typing
cursor_trail = 0.8                   # 0 = rigid glide .. 1 = longest smear
cursor_vfx = "none"                  # railgun | torpedo | pixiedust | sonicboom | ripple | wireframe
scroll_animation_ms = 250            # smooth-scroll spring; 0 = instant
wobbly = false                       # elastic pop for the palette and settings page
keymap = "overheat"                  # or "vscode": Ctrl+arrows move by VS Code words
inlay_hints = "auto"                 # auto (Rust only) | true (also C/C++) | false
file_icons = "overheat"              # "overheat" | "minimal" | "none"
bracket_colors = true                # ( [ { coloured by nesting depth
scope_highlight = true               # tint the { } scopes around the cursor
occurrence_underline = true          # mark the identifier under the cursor
opacity = 1.0                        # 0.5-1.0: translucent background, opaque text
terminal_shell = "pwsh -NoLogo"      # any shell; default: $SHELL / PowerShell
remote_monitor = true                # host stats strip while on Remote-SSH
local_monitor = false                # the same strip for this computer
command_center = true                # search box above the tabs; false for a minimal look
status_bar = true                    # View: Toggle Status Bar; false hides the bar
status_bar_hidden = "encoding,eol"   # status bar items to hide: remote, branch, sync, problems,
                                     # tasks, task, position, indent, encoding, eol, language, lsp, bell
tab_width = 4                        # columns per indent level and per tab
insert_spaces = true
indent_mode = "off"                  # "off" | "auto" | "virtual" (see below)
debug.gdb_path = "gdb"               # debug adapters (gdb >= 14 for its DAP server)
debug.lldb_dap_path = "lldb-dap"
debug.codelldb_path = "codelldb"     # plus debug.codelldb_args if your build needs them
debug.open_console_on_start = true   # show the Debug Console when a session starts
debug.open_view_on_start = true      # and the Run and Debug view
debug.inline_values = true
debug.rust_step_into_std = false     # true: Step Into also enters core/alloc/std
debug.trace = false                  # log DAP traffic to the Debug Console
format_on_save = false               # format with the language server (clang-format, rustfmt)
pets = false                         # foxes in a strip under the editor (View: Toggle Pets)
pet_count = 3                        # 1 = the mother fox, 2-3 = plus one or two kits
pet_kit_color = "red"                # first kit's coat: "red" | "arctic" | "silver"
```

<details>
<summary><b>Structural indentation</b></summary>

<br>

Indentation is computed from the code structure, as in 4coder: brace and bracket depth
(with tree-sitter telling what each `{` opens), continued statements, `case` labels,
access specifiers, preprocessor lines, wrapped argument lists and closing brackets. C, C++
and Rust have their own rules; JavaScript, TypeScript, Go, Java, JSON, CSS and Zig get brace
depth; languages where indentation is meaningful (Python, YAML...) are left alone.

- **Reindent Selection / Reindent File** (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>I</kbd> /
  <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Alt</kbd>+<kbd>I</kbd>) work in every mode.
- `indent_mode = "auto"`: every edit re-indents the lines it touched, in the same undo step.
  Typing `}` dedents, Enter lands at the computed indent, Tab at the indent re-indents.
- `indent_mode = "virtual"` (experimental): the file's own leading whitespace is ignored and
  every line is drawn at its computed indent; the caret never enters the hidden whitespace,
  and copy produces the computed indentation. `indent_write_on_save = true` writes it into
  the file when saving. Word wrap shows the real whitespace.
- `indent_namespaces = false` and `indent_case_labels = true` pick the C++ style.

</details>

<details>
<summary><b>Custom themes</b></summary>

<br>

Drop a `.toml` file into `themes/`. Set `base` to inherit everything you don't override:

```toml
name = "Ember"
base = "Overheat Dark"
dark = true

[ui]
accent = "#ff6a00"

[editor]
background = "#141210"
current_line = "#1f1a16"

[syntax]
keyword = "#ff8a3d"
string = "#ffd27a"
comment = "#7d6e60"
```

Pick it with <kbd>Ctrl</kbd>+<kbd>K</kbd> <kbd>Ctrl</kbd>+<kbd>T</kbd>. Colours are `#rrggbb` or `#rrggbbaa`; theme files
reload when you save them. Structure highlighting has its own `[editor]` keys: `bracket1` to `bracket6`
(depth colours; derived from the terminal palette when a theme sets only that), `scope_tint`,
`scope_boundary`, `occurrence`, `jump_line`, and `occurrence_style` / `jump_line_style`
(`underline`, `box` or `background`). `themes/overheat-dark.example.toml` lists every key.

</details>

<details>
<summary><b>Workspaces</b></summary>

<br>

A workspace is a named set of root folders (local paths or `ssh://host/path`) plus the
open tabs with cursor and scroll positions, the split layout, the terminal and sidebar
state, and optional settings overrides. Each one is a file in `workspaces/<name>.toml`:

```toml
name = "overheat"
folders = ["/home/me/Overheat", "ssh://devbox/srv/api"]   # first = primary

[settings]          # applied while the workspace is open, never written to settings.toml
theme = "Overheat Light"
word_wrap = true    # also: font_family, font_size, minimap, breadcrumbs, ligatures, ...
```

- **Nothing opens by itself.** Startup and *File: Open Folder...* never load a workspace;
  when a folder belongs to one, the status bar and the welcome screen point it out.
- **Switcher** (<kbd>Ctrl</kbd>+<kbd>R</kbd>): recent first, fuzzy filter; inside a workspace
  <kbd>Ctrl</kbd>+<kbd>R</kbd> <kbd>Enter</kbd> jumps back to the previous one.
- **Autosave:** the session is saved when you switch away, close it or quit, but only for a
  workspace you opened or saved yourself.
- Commands: *Save Workspace As...*, *Add Folder to Workspace...* (multi-root explorer),
  *Close Workspace*, *Delete Workspace...*, *Edit Workspace File*.
- A project can ship a shared `.overheat-workspace` file (same format, folders relative to
  it); your personal tabs and layout for it stay in the config folder.

</details>

<details>
<summary><b>Build tasks, problems and linting</b></summary>

<br>

*Tasks: Run Task...* lists every task; <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>B</kbd> runs the
default build task and <kbd>Ctrl</kbd>+<kbd>F5</kbd> the default run task (<kbd>F5</kbd> is left
for the debugger). Output goes to the **TASK** tab of the bottom panel, next to **PROBLEMS** and
**TERMINAL**; the status bar shows a spinner while it runs and the error/warning counts after.
<kbd>Ctrl</kbd>+<kbd>Break</kbd> (or the stop button, or <kbd>Ctrl</kbd>+<kbd>C</kbd> in the task
terminal) cancels. Open files are saved first, like VS Code's `task.saveBeforeRun`.

- **Detected:** CMake (`CMakePresets.json` / `CMakeUserPresets.json` configure, build and test
  presets, otherwise `cmake -S . -B build` + `cmake --build build`; a build whose folder is not
  configured yet runs its configure step first), Make (`make` plus the Makefile's targets; `run`,
  `test` and `check` targets join those groups) and Cargo (`build`, `check`, `clippy`, `test`,
  `run`, `clean`, with `--message-format=json-diagnostic-rendered-ansi` so problems are exact
  and rustc's machine-applicable suggestions become quick fixes).
- **`.vscode/tasks.json`** is imported too: `label`, `type` (`shell`, `process`, `cargo`),
  `command`, `args`, `options.cwd` / `options.env`, the `linux` / `windows` / `osx` overrides,
  `group` (`build` / `test`, `isDefault`), `dependsOn` and `problemMatcher` (`$gcc`, `$rustc`,
  `$msCompile`, or an object with a `base`). Comments and trailing commas are fine.
- **`.overheat/tasks.toml`** (*Tasks: Configure Tasks* creates it, listing the detected tasks):

```toml
[[task]]
label = "build"                  # shown in Run Task...; a detected task with this label is replaced
command = "make -j8"             # a shell command line (sh -c, cmd /c on Windows), or
# program = "cargo"              # a program run directly,
# args = ["build", "--release"]  #   with its arguments
cwd = "${workspaceFolder}"       # default: the project folder
env = { CFLAGS = "-O2" }
group = "build"                  # build | test | run
default = true                   # Ctrl+Shift+B (build) / Ctrl+F5 (run) pick it
matcher = ["gcc"]                # gcc, msvc, cmake, rustc, cargo-json, generic; or VS Code's $gcc, ...
depends_on = ["configure"]       # labels run first, in order; the chain stops at the first failure
```

  Variables: `${workspaceFolder}`, `${workspaceFolderBasename}`, `${file}`, `${fileDirname}`,
  `${fileBasename}`, `${fileBasenameNoExtension}`, `${relativeFile}`, `${lineNumber}`,
  `${env:NAME}`.
- **Problem matchers:** `gcc` (gcc and clang, with "In file included from" chains and template
  instantiation notes kept with the error they explain), `msvc` (`file(line,col): error C1234:`),
  `cmake` (`CMake Error at file:line`), `rustc` (`error[E0308]` + `--> file:line:col`, and
  panics), `cargo-json` (cargo's JSON messages) and `generic` (`file:line[:col]: message`).
  Build problems show in the Problems panel and as squiggles in open files until the next run.
- **Linting:** clangd runs clang-tidy when the project has a `.clang-tidy` (see
  `tests/projects/c/.clang-tidy`); its findings and quick fixes appear like any other diagnostic.
  `cargo clippy` is a detected task. <kbd>Ctrl</kbd>+<kbd>.</kbd> lists the language server's code
  actions for the cursor plus the build's suggestions on that line, and applies the edit
  (several files at once when needed).
- **Terminal links:** <kbd>Ctrl</kbd>+hover underlines `file:line:col`, `file:line`,
  `file(line,col)`, `--> file:line:col` and `File "x.py", line 3`; <kbd>Ctrl</kbd>+click opens
  them. Relative paths resolve against the terminal's (or task's) folder, then the project roots.

</details>

<details>
<summary><b>Key bindings, language servers, AI chat</b></summary>

<br>

- **Key bindings:** use the shortcut editor in Settings, or edit `keybindings.json`
  (`{"Ctrl+Alt+T": "toggle_terminal"}`).
- **Language servers:** C and C++ use `clangd`, Rust uses `rust-analyzer`, from your `PATH`. One
  server runs at a time, started by the first C/C++ or Rust file you open.
  - clangd needs a `compile_commands.json` for accurate results. With CMake, configure with
    `cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON` (or `set(CMAKE_EXPORT_COMPILE_COMMANDS ON)`).
    clangd finds it in the project folder or `build/`; another build folder directly under the
    project (`build-release/`, `cmake-build-debug/`) is passed with `--compile-commands-dir`.
  - rust-analyzer starts in the folder of the `Cargo.toml` (the project folder if it has one, else
    the nearest one above the file). Its indexing progress shows in the status bar; navigation
    answers get complete once it finishes.
  - Inlay hints (parameter names, deduced types) are on for Rust and off for C/C++ by default:
    clangd's parameter hints make short call-heavy C++ lines much wider. *View: Toggle Inlay Hints*
    flips the `inlay_hints` setting.
  - Rename edits open files in place (one undo step each) and rewrites files that are not open on
    disk (written to a temporary file, then renamed over the original); the status bar sums it up.
- **AI chat (draft):** choose a backend with *AI: Select Backend*. Any OpenAI-compatible
  `/v1/chat/completions` endpoint works. API keys are read from the `OVERHEAT_LLM_API_KEY`
  environment variable and are never written to disk.
- **Remote-SSH:** *Remote-SSH: Connect to Host...* reads `~/.ssh/config` (override with
  `OVERHEAT_SSH_CONFIG`).
- **Remote monitor:** while connected, a strip above the status bar shows the host's CPU,
  RAM, disk, network, load and uptime, sampled every 2 s over a second SSH connection
  (same login, host key pinned) by one small `sh` script reading `/proc`, `df` and `ps`.
  Click it, or run *Remote-SSH: Show System Monitor Details*, for the detail card. macOS
  and BSD hosts show what they can (load, uptime, memory total, disks). Toggle it in
  Settings or with *Remote-SSH: Toggle Remote Monitor*; *View: Toggle Local System
  Monitor* shows the same strip for this computer.

</details>

## 🧩 Under the hood

```
SDL3 window ─▶ App (event loop, layout, commands)
                 ├─ EditorView ─▶ Editor ─▶ TextBuffer (piece table, undo, change log)
                 │                   └──▶ Syntax (tree-sitter, incremental + async parse)
                 ├─ Terminal, FileTree, SCM, Search, Chat, Palette, Settings …
                 └─ Renderer2D ─▶ one SSBO of instanced quads ─▶ Vulkan (1 draw / frame)
                                   ▲ FontAtlas: FreeType + HarfBuzz, lazy glyph cache
platform/ (POSIX · Win32)   lsp/ (JSON-RPC)   debug/ (DAP)   git/ (libgit2)   ssh/ (libssh2 + SFTP)
```

- **Renderer:** every element is a `Quad` (rect, clip, colour, kind) written into a host-visible
  storage buffer. The vertex shader expands instances, and the fragment shader handles clipping,
  fades, rounded corners, subpixel glyph sampling and squiggles. Colours are blended in linear
  space on an sRGB swapchain.
- **Text:** glyphs are rasterised lazily into a 2048² atlas. HarfBuzz runs are cached per line, so
  ligatures cost nothing after the first frame.
- **File icons:** a small icon font generated from code (`assets/icons/`) and embedded in the
  binary. Marks go through the glyph path, so they follow zoom and stay sharp; the tinted tile
  behind each one is a pixel-snapped quad, coloured per file type for dark or light themes.
- **Editor core:** a piece table with positional undo groups and a change log that feeds
  tree-sitter's incremental `ts_tree_edit`. A fuzz test with ASan/UBSan guards it.
- **Platform layer:** `src/platform/` wraps processes, pseudo-terminals (forkpty / ConPTY),
  paths and shared libraries, so the rest of the code is OS-agnostic.

```
src/
├── app.cpp            workbench: layout, commands, sessions, settings
├── renderer/          Vulkan context, quad renderer, font atlas
├── editor/            buffer, cursors, editor ops, tree-sitter syntax, indentation
├── ui/                editor view, terminal, panels, palette, settings, problems
├── tasks/             build tasks, problem matchers, terminal links (tasks_glue.cpp wires them)
├── platform/          POSIX + Win32 implementations
├── lsp/ git/ ssh/     language servers, libgit2, libssh2
├── debug/             DAP client, session model, breakpoints, launch configurations
shaders/               quad.vert / quad.frag (GLSL → SPIR-V, embedded)
assets/icons/          file-icon font and its generator (embedded at build time)
packaging/             windows/ (NSIS, MinGW toolchain), linux/, arch/
third_party/           tree-sitter core + C/C++/Rust grammars (MIT)
```

## 🗺 Roadmap

Next up: hover tooltips, rename, symbol search, a debugger, builds, Git and language
servers over Remote-SSH, more grammars, and tool use in the AI chat. See
**[TODO.md](TODO.md)** for the full list and known limitations.

## 📄 License

Overheat is licensed under the **[Apache License 2.0](LICENSE)**. Vendored tree-sitter code is MIT
(`third_party/`), and the bundled fonts are SIL OFL 1.1 (Hack: MIT); see
[assets/fonts/README.md](assets/fonts/README.md).

## 🙏 Acknowledgements

Built on [SDL3](https://libsdl.org), [Vulkan](https://www.vulkan.org),
[FreeType](https://freetype.org), [HarfBuzz](https://harfbuzz.github.io),
[tree-sitter](https://tree-sitter.github.io), [libgit2](https://libgit2.org) and
[libssh2](https://libssh2.org). Ships with
[JetBrains Mono Nerd Font](https://www.nerdfonts.com), Fira Code, Cascadia Code, Iosevka,
Maple Mono, Source Code Pro, Hack, IBM Plex Mono, Geist Mono and Monaspace.

<div align="center">
<br>
<img src="assets/logo/overheat-64.png" width="32" alt=""><br>
<sub>Made with too many frames per second.</sub>
</div>
