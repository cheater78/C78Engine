#!/bin/bash

# WIP build script

parent_path=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)

run_compiler=()
run_premake=()
pkg_install=()

# platform detection
if [[ "$OSTYPE" == "linux-gnu"* ]]; then # linux

    source /etc/os-release

    if [[ "$ID" == "debian" || "$ID_LIKE" == *debian* ]]; then
        pkg_install=(apt install -y)
        vulkan_packages=(libvulkan-dev)
    else
        pkg_install=(pacman -Sy --needed --noconfirm)
        vulkan_packages=(vulkan-headers vulkan-icd-loader)
    fi

    # test git
    if ! command -v git >/dev/null 2>&1; then
        read -r -p "git not found! Do you want to install it? (Y/n) " confirm
        [[ -z "$confirm" || "$confirm" == [yY] || "$confirm" == [yY][eE][sS] ]] || exit 1
        sudo "${pkg_install[@]}" git
    fi

    if [[ -n "${VULKAN_SDK:-}" ]]; then
        vulkan_include_dir="$VULKAN_SDK/include"
    else
        vulkan_include_dir="/usr/include"
    fi
    vulkan_core_header="$vulkan_include_dir/vulkan/vulkan_core.h"
    vulkan_header_version=""
    if [[ -f "$vulkan_core_header" ]]; then
        vulkan_header_version=$(awk '$1 == "#define" && $2 == "VK_HEADER_VERSION" { print $3; exit }' "$vulkan_core_header")
    fi
    vulkan_loader_available=false
    if [[ -n "${VULKAN_SDK:-}" ]]; then
        if [[ -f "$VULKAN_SDK/lib/vulkan.so" || -f "$VULKAN_SDK/lib/libvulkan.so" ]]; then
            vulkan_loader_available=true
        fi
    elif ldconfig -p 2>/dev/null | grep -q 'libvulkan\.so '; then
        vulkan_loader_available=true
    fi
    if [[ ! "$vulkan_header_version" =~ ^[0-9]+$ ]] || (( vulkan_header_version < 318 )) || [[ "$vulkan_loader_available" != true ]]; then
        echo "Vulkan development files are missing or too old; NVRHI requires Vulkan-Headers 1.4.318 or newer."
        if [[ -n "${VULKAN_SDK:-}" ]]; then
            echo "Update VULKAN_SDK or unset it to use system Vulkan development files."
            exit 1
        fi

        read -r -p "Install the Vulkan development packages? (Y/n) " confirm
        [[ -z "$confirm" || "$confirm" == [yY] || "$confirm" == [yY][eE][sS] ]] || exit 1
        sudo "${pkg_install[@]}" "${vulkan_packages[@]}"
        vulkan_header_version=""
        if [[ -f "$vulkan_core_header" ]]; then
            vulkan_header_version=$(awk '$1 == "#define" && $2 == "VK_HEADER_VERSION" { print $3; exit }' "$vulkan_core_header")
        fi
        if ldconfig -p 2>/dev/null | grep -q 'libvulkan\.so '; then
            vulkan_loader_available=true
        fi
        if [[ ! "$vulkan_header_version" =~ ^[0-9]+$ ]] || (( vulkan_header_version < 318 )) || [[ "$vulkan_loader_available" != true ]]; then
            echo "Required Vulkan development files are still unavailable."
            exit 1
        fi
    fi

    git -C "$parent_path" submodule update --init --recursive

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
