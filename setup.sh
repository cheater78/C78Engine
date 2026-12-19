#!/bin/bash

# WIP build script

parent_path=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)

run_compiler=()
run_premake=()
pkg_install=()

# test Vulkan SDK
if [[ -z "${VULKAN_SDK:-}" || ! -d "$VULKAN_SDK" ]]; then
    echo "VULKAN_SDK not found! The VulkanSDK has to be installed and the VULKAN_SDK system variable has to be set!"
    exit 1
fi

# platform detection
if [[ "$OSTYPE" == "linux-gnu"* ]]; then # linux

    source /etc/os-release

    if [[ "$ID" == "debian" || "$ID_LIKE" == *debian* ]]; then
        pkg_install=(apt install -y)
    else
        pkg_install=(pacman -Sy --needed --noconfirm)
    fi

    # test git
    if ! command -v git >/dev/null 2>&1; then
        read -r -p "git not found! Do you want to install it? (Y/n) " confirm
        [[ -z "$confirm" || "$confirm" == [yY] || "$confirm" == [yY][eE][sS] ]] || exit 1
        sudo "${pkg_install[@]}" git
    fi

    # test make
    if ! command -v make >/dev/null 2>&1; then
        read -r -p "make not found! want to install it? (Y/n) " confirm
        [[ -z "$confirm" || "$confirm" == [yY] || "$confirm" == [yY][eE][sS] ]] || exit 1
        sudo "${pkg_install[@]}" make bear
    fi
    # test bear
    if ! command -v bear >/dev/null 2>&1; then
        read -r -p "bear not found! want to install it? (Y/n) " confirm
        [[ -z "$confirm" || "$confirm" == [yY] || "$confirm" == [yY][eE][sS] ]] || exit 1
        sudo "${pkg_install[@]}" bear
    fi
    run_compiler=(bear -- make -j "$(( $(nproc) + 1 ))") # nproc works for gnu only!

    # test premake
    if command -v premake >/dev/null 2>&1; then
        run_premake=(premake gmake2)
    else
		if ! [ -x "$parent_path/vendor/premake/bin/release/premake5" ]; then
            echo "premake not found! updating submodules"
            git submodule update --init --recursive
            echo "compiling premake"
            cd "$parent_path/vendor/premake/"
            make -f Bootstrap.mak linux      # Linux and similar Posix systems
            cd "$parent_path"
        fi
        run_premake=("$parent_path/vendor/premake/bin/release/premake5" gmake2)
    fi
    
elif [[ "$OSTYPE" == "darwin"* ]]; then # Mac OSX
    echo "Mac OSX is currently not supported!"
    #make -f Bootstrap.mak osx        # for premake on Mac OS X
    exit 1
elif [[ "$OSTYPE" == "cygwin" ]]; then # POSIX compatibility layer and Linux environment emulation for Windows
    echo "WSL is currently not supported!"
    exit 1
elif [[ "$OSTYPE" == "msys" ]]; then # Lightweight shell and GNU utilities compiled for Windows (part of MinGW)
    echo "MinGW is currently not supported!"
    exit 1
elif [[ "$OSTYPE" == "win32" ]]; then # windows(does not work, but if u read this do this below)
	powershell.exe -ExecutionPolicy Bypass -File setupWindows.ps1
    exit 1
elif [[ "$OSTYPE" == "freebsd"* ]]; then # FreeBSD
    echo "FreeBSD is currently not supported!"
    exit 1
else
    echo "Failed to detect your platform! ('$OSTYPE' is not supported!)"
    exit 1
fi

echo "==== Creating project files($OSTYPE) ===="
"${run_premake[@]}"

echo "==== Compiling started($OSTYPE) ===="
"${run_compiler[@]}"
