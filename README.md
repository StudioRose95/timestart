# timestart

## Index

- [Description](#description)
- [Installation](#installation)
- [Build from source](#build-from-source)
- [Usage](#usage)
- [License](#license)
- [Code of conduct](#code-of-conduct)

## Description

`timestart` is a lightweight task scheduler for Linux, macOS, and Windows. It uses native system APIs and the header-only [toml11](https://github.com/ToruNiina/toml11) library.

## Installation

Download the installer for your operating system from [GitHub Releases](https://github.com/StudioRose95/timestart/releases) and run it using the standard installation procedure for that platform.

## Build from source

### Requirements

- CMake 3.20 or later
- A C++20-compatible compiler
- Git
- Internet access during the initial build, so CMake can download `toml11`

### Linux

Install the required build tools using your distribution's package manager.

Debian and derivatives:

```bash
sudo apt update
sudo apt install build-essential git cmake
```

Fedora and derivatives:

```bash
sudo dnf install gcc-c++ git cmake
```

Arch Linux and derivatives:

```bash
sudo pacman -S base-devel git cmake
```

Clone and build the project:

```bash
git clone https://github.com/StudioRose95/timestart.git
cd timestart
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_ONLY=All
cmake --build build --config Release
```

### macOS

Install Xcode Command Line Tools and CMake:

```bash
xcode-select --install
brew install cmake
```

Then clone and build the project:

```bash
git clone https://github.com/StudioRose95/timestart.git
cd timestart
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_ONLY=All
cmake --build build --config Release
```

### Windows

Install Visual Studio 2019 or later with the **Desktop development with C++** workload and Git. Open a Developer Command Prompt for Visual Studio, then run:

```bat
git clone https://github.com/StudioRose95/timestart.git
cd timestart
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_ONLY=All -DPACK=OFF
cmake --build build --config Release
```

## Usage

Set `TIMESTART_INSTALLATION` to the directory that contains the `disabled` and `enabled` process folders before using the command-line interface.

Display the built-in help:

```bash
timestart help
```

Available commands:

- `timestart mkproc`: Create a disabled process configuration.
- `timestart enable <name>`: Move a process from `disabled` to `enabled`.
- `timestart disable <name>`: Move a process from `enabled` to `disabled`.
- `timestart list`: List process configurations.

For example, create a process by passing options:

```bash
timestart mkproc --name backup --command "backup-script" --hour 19:00 --date "15/*/*"
```

Or run `mkproc` without options to enter the process name and command interactively:

```bash
timestart mkproc
```

Supported `mkproc` options are `--name`, `--command`, `--user`, `--hour`, `--date`, and `--requires`.

## License

This project is licensed under the GNU General Public License v3.0. See [LICENSE](LICENSE) for details.

## Code of conduct

See [Code of conduct](Code_of_conduct.md).
