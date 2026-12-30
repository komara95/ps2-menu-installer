#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <iopheap.h>
#include <sbv_patches.h>
#include <debug.h>
#include <libpad.h>
#include <elf-loader.h>
#include <stdio.h>
#include <unistd.h>

#define IRX(name) \
    extern unsigned char name##_irx[]; \
    extern unsigned int size_##name##_irx
#define LOAD(name) SifExecModuleBuffer(name##_irx, size_##name##_irx, 0, NULL, NULL)
#define COUNT(a) (int)(sizeof(a) / sizeof((a)[0]))

IRX(iomanX);
IRX(bdm);
IRX(bdmfs_fatfs);
IRX(usbd);
IRX(usbmass_bd);

typedef struct { const char *label, *path; } Item;

static const Item items[] = {
    {"FMCBinst-1953", "FMCBinst-1953/FMCBInstaller.elf"},
    {"FMCBinst-1963", "FMCBinst-1963/FMCBInstaller.elf"},
    {"FMCBinst-1964", "FMCBinst-1964/FMCBInstaller.elf"},
    {"FMCBinst-1965", "FMCBinst-1965/FMCBInstaller.elf"},
    {"FMCBinst-1966", "FMCBinst-1966/FMCBInstaller.elf"},
    {"Free_McBoot_1.8b", "Free_McBoot_1.8b/FREE_MCBOOT.ELF"},
    {"FunTuna-Fork_Installer", "FunTuna-Fork_Installer.ELF"},
    {"OPENGATE OPL 1.2", "OPENGATE OPL 1.2.ELF"},
    {"OPENGATE_INSTALLER", "OPENGATE_INSTALLER.ELF"},
    {"OPENGATE_PS2LAUNCHER", "OPENGATE_PS2LAUNCHER.ELF"},
};

static const char *roots[] = {
    "mass:/INSTALLER/", "mc0:/INSTALLER/", "mc1:/INSTALLER/", "mass1:/INSTALLER/"
};

static char padBuf[256] __attribute__((aligned(64)));

static void init(void)
{
    SifInitRpc(0);
    while (!SifIopReset("", 0)) {}
    while (!SifIopSync()) {}
    SifInitRpc(0);
    SifLoadFileInit();
    SifInitIopHeap();
    sbv_patch_enable_lmb();

    SifLoadModule("rom0:SIO2MAN", 0, NULL);
    SifLoadModule("rom0:MCMAN", 0, NULL);
    SifLoadModule("rom0:MCSERV", 0, NULL);
    SifLoadModule("rom0:PADMAN", 0, NULL);

    LOAD(iomanX);
    LOAD(bdm);
    LOAD(bdmfs_fatfs);
    LOAD(usbd);
    LOAD(usbmass_bd);
    sleep(2); /* beri waktu USB terdeteksi */

    padInit(0);
    padPortOpen(0, 0, padBuf);
    init_scr();
}

static void draw(int sel, const char *msg)
{
    int i;
    scr_clear();
    scr_printf("\n\n   MENU INSTALLER PS2\n\n");
    for (i = 0; i < COUNT(items); i++)
        scr_printf("   %s %s\n", i == sel ? ">" : " ", items[i].label);
    scr_printf("\n   Atas/Bawah: pilih   X: jalankan\n\n   %s\n", msg);
}

static unsigned int buttons(void)
{
    struct padButtonStatus pad;
    int state = padGetState(0, 0);

    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1)
        return 0;
    if (!padRead(0, 0, &pad))
        return 0;
    return 0xffff ^ pad.btns;
}

static void launch(const char *file)
{
    char path[128];
    int i;

    for (i = 0; i < COUNT(roots); i++) {
        FILE *f;
        snprintf(path, sizeof(path), "%s%s", roots[i], file);
        f = fopen(path, "rb");
        if (f == NULL)
            continue;
        fclose(f);
        padPortClose(0, 0);
        padEnd();
        LoadELFFromFile(path, 0, NULL);
        /* hanya sampai di sini kalau gagal dimuat */
        padInit(0);
        padPortOpen(0, 0, padBuf);
        break;
    }
}

int main(void)
{
    int sel = 0;
    unsigned int old = 0;

    init();
    draw(sel, "");

    for (;;) {
        unsigned int now = buttons();
        unsigned int pressed = now & ~old;
        old = now;

        if (pressed & (PAD_UP | PAD_DOWN)) {
            int step = (pressed & PAD_UP) ? COUNT(items) - 1 : 1;
            sel = (sel + step) % COUNT(items);
            draw(sel, "");
        } else if (pressed & PAD_CROSS) {
            draw(sel, "Memuat...");
            launch(items[sel].path);
            draw(sel, "Gagal: file tidak ada atau tidak bisa dimuat.");
        }
        usleep(16000);
    }
}
