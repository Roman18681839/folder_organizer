# My first OS

An experimental desktop system that combines a Linux-based everyday environment with access to a genuine Windows environment for software that needs Windows.

## The goal

Make a polished, fast, keyboard-friendly desktop inspired by Omarchy, with Linux development tools, gaming support, a curated set of ethical security tools, and optional AI helpers. Windows-only programs can be used through a Windows virtual machine or, on suitable hardware, a separate Windows installation.

This project does not promise perfect support for every app or device. Windows and Linux programs can depend on different drivers, system services, hardware, and anti-cheat systems. The prototype will make these tradeoffs visible and test apps individually.

## First prototype

Start with a customized Arch Linux desktop inside a virtual machine. The first setup files are in [`vm/README.md`](vm/README.md) and [`vm/setup-arch-vm.sh`](vm/setup-arch-vm.sh). This first milestone includes:

- A custom Hyprland desktop theme, launcher, terminal, and keyboard shortcuts.
- Firefox, VS Code, and common desktop and developer packages.
- A separate Windows virtual machine for apps that need Windows, planned as a later milestone.

The VM setup script is meant to be run inside a newly created Arch Linux guest, not on the Windows host. A VM program is not currently available in this workspace, so the VM itself still needs to be created on the user's computer.

## Build stages

1. Create and install the Arch Linux guest using the steps in `vm/README.md`.
2. Apply the desktop setup and adjust its look.
3. Add Windows access and work through the requested apps one by one.
4. Add a small security-learning toolkit for authorized lab use.
5. Add AI helpers with clear, user-controlled permissions.

## App support plan

| App or goal | Initial approach |
| --- | --- |
| Word, Excel, PowerPoint | Microsoft 365 in a browser; Windows VM for desktop editions |
| Photoshop | Windows VM |
| Steam | Linux Steam with Proton; test each game |
| Epic Games | Evaluate a compatible launcher; test each game |
| VS Code | Linux app |
| Visual Studio | Windows VM |
| Kali tools | Curated Linux packages, preferably in isolated lab environments |
| AI agents | Add after the base system works; require approval for consequential actions |

## Decisions still needed

- Target computer and hardware, especially RAM, graphics card, and available disk space.
- Whether to begin with a virtual-machine image or a USB-bootable image.
- Desktop style, project name, and preferred colors.

## Safety and recovery

The first prototype should run in a virtual machine or from a USB drive without changing the computer's existing operating system. Do not install it over an existing system until there is a tested recovery plan and the user chooses to do that.
