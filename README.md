 # timestart
## Index
 * [Description](#description)
 * [Installation](#installation)
 * [Build from source](#build-from-source)
 * [Use](#use)
 * [License](#license)
 * [Code of conduct](#code-of-conduct)

## Description
`timestart` is a lightweight, fast, and simple task scheduler. 
It uses native system APIs and [*header-only*](https://google.com/search?q=header-only) libraries such as [*toml11*](https://toruniina.github.io/toml11).

## Installation
`timestart` is as easy to install as it is to use. 
Simply download the installer for your operating system from [GitHub Releases](https://github.com/StudioRose95/timestart/releases) and run it like any standard application.
You install the project, and ready. It's have a filosofy *Install and use*.

## Build from source
To build `timestart` from source, you need to follow a series of steps, based on your OS.

### Windows
First, check if you have VS 2019 or later. In my local compilations I prefer VS 2026, because its have the needed for build this and other projects.
Install VS if you don't have it installed, check the year, install git if you don't have it installed, open an cmd an run this commands (replace [VS-Initializer] by your dir to VS var initializer, search it in google if you don't know):
```bash
"[VS-Initializer]"
git clone https://github.com/StudioRose95/timestart
cd timestart
cmake -B build -DCMAKE_BUILD_TYPE=Release -DPACK=OFF
cmake --build build
```
If you don't have very much resources, run that, but in the first command of cmake, add `-G "Ninja"`, included on VS from 2019 version. Latest, run `postinst-bfs-user.bat` or `postinst-bfs-global.bat`, based on the instalation that you wanna. After that, move the executables to an specific dir, move `packaging/windows/timestart`.init.bat to `C:\Users\%USERNAME%\AppData\Roaming\Microsoft\Windows\Start Menu\Programs\Startup\`, in that way, is normal that be opened an black window, latest it's closed.

### Linux
On linux is easy. Only install the required tools, based on your distribution.
On Debian or based distributions: 
```bash
sudo apt update
sudo apt install build-essential git cmake 
```

On fedora or based distributions
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install git cmake
```
On Arch or based distributions:
```bash
sudo pacman -S base-devel git cmake
```
Here is more easy, only four commands: 
```bash
git clone https://github.com/StudioRose95/timestart.git
cd timestart
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_ONLY=All
cmake --build build
```
### MacOS
I don't know the process here... On really, i know:
First install cmake and xcode. On your terminal:
```bash
xcode-select --install
brew install cmake
```
Latest, the same commands of linux:
```bash
git clone https://github.com/StudioRose95/timestart.git
cd timestart
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_ONLY=All
cmake --build build
```

## Use
`timestart` "does have an CLI" easy to use. The CLI can join you to the exit of started/waiting for start process, enable by an date and hour, and another things... 
Here is listed and "explicated" all the commands.
   
 * `help`: The classic. Shows the help menu and exit. 
 * `list`: Lists the enable process, skip 3 lines, lists the disabled process, and exit.
 * `disable`: Disable an enabled process.
 * `join`: The most complex... for me. Joins your shell to the exit of an "started/waiting for start process".
 Command (replace [p] by the name of the process that you wanna to join):
 ```bash
 timestart join [p]
 ```
 * `enable`: Enables an process staying in `%TIMESTART_PROCESS%/disabled`.
 * `mkproc`: Makes an process at `%TIMESTART_INSTALLATION%/disabled`, with name, description, executable, date, hour...
 

## License
The project counts with an GNU GPLv3, that you can [see here](LICENSE).

## Code of conduct
It's very long to write all Code of conduct of timestart here, but you can [see here](Code_of_conduct.md)