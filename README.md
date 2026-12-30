# PS2 Installer

A simple PlayStation 2 menu for launching FMCB, FunTuna, and OPENGATE installers from one screen.

## How to Use
1. Format a USB drive as FAT32 or exFAT (MBR), or use a memory card.
2. Create an `INSTALLER` folder in the root.
3. Copy your installers into it. Keep each installer's files together in its own folder, and use the exact names below:
   - `FMCBinst-1953/FMCBInstaller.elf`
   - `FMCBinst-1963/FMCBInstaller.elf`
   - `FMCBinst-1964/FMCBInstaller.elf`
   - `FMCBinst-1965/FMCBInstaller.elf`
   - `FMCBinst-1966/FMCBInstaller.elf`
   - `Free_McBoot_1.8b/FREE_MCBOOT.ELF`
   - `FunTuna-Fork_Installer.ELF`
   - `OPENGATE OPL 1.2.ELF`
   - `OPENGATE_INSTALLER.ELF`
   - `OPENGATE_PS2LAUNCHER.ELF`
4. Run `PS2-INSTALLER.ELF` with wLaunchELF.
5. Select with **Up/Down** and press **X**.

## Notes
- Search order: `mass:`, `mc0:`, `mc1:`, `mass1:`
- Installer files are not included.
- Back up your memory card before installing anything. Use at your own risk.
