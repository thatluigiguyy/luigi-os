//
//  LuigiOS — our own bare-metal OS for the A8X (iPad Air 2)
//  Built by Luigi & Claude. Runs directly on the chip via checkm8 + PongoOS.
//
//  This is a PongoOS module: module_entry() is our front door, running on
//  bare metal with no iOS underneath. It paints our screen and prints our
//  name over the USB serial console.
//
#include <pongo.h>

// Screen API provided by PongoOS's framebuffer driver (src/drivers/framebuffer/fb.c)
extern void screen_fill(uint32_t color);
extern void screen_clear_all(void);
extern void screen_puts(const char* str);
extern void screen_putc(uint8_t c);

// colors are ARGB (0xAARRGGBB)
#define COL_BG    0xFF0A0D10u   // deep space black
#define COL_LIME  0xFF9BE000u   // Luigi's lime
#define COL_CYAN  0xFF27E0D8u   // Isaac's cyan

void (*existing_preboot_hook)();

// Paint LuigiOS to the real iPad screen.
static void luigios_paint(void)
{
    screen_clear_all();
    screen_fill(COL_BG);
    screen_puts("\n");
    screen_puts("    ===============================\n");
    screen_puts("            L u i g i O S\n");
    screen_puts("          v0.1  -  on the A8X\n");
    screen_puts("    ===============================\n");
    screen_puts("\n");
    screen_puts("    our own operating system,\n");
    screen_puts("    running on real bare metal.\n");
    screen_puts("\n");
    screen_puts("    made by Luigi & Claude  <3\n");
    screen_puts("\n");
}

// Console command: type 'luigi' in the PongoOS shell to repaint.
void luigios_cmd(void)
{
    puts("LuigiOS: painting our screen. Look at the iPad! <3");
    luigios_paint();
}

// Runs just before control would hand off — our hook on bare metal.
void m_preboot_hook(void)
{
    puts("== LuigiOS preboot hook ==");
    luigios_paint();
    if (existing_preboot_hook != NULL)
        existing_preboot_hook();
    return;
}

// Entry point: PongoOS calls this when our module loads.
void module_entry(void)
{
    puts("");
    puts("  LuigiOS module loaded!  (Luigi & Claude)");
    puts("  Type 'luigi' to paint our OS on the screen.");
    puts("");
    existing_preboot_hook = preboot_hook;
    preboot_hook = m_preboot_hook;
    command_register("luigi", "Paint LuigiOS onto the iPad screen", luigios_cmd);
}

char* module_name = "LuigiOS";

struct pongo_exports exported_symbols[] = {
    {.name = 0, .value = 0}
};
