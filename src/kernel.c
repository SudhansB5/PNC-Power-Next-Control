void clear_screen() {
    char *video_memory = (char *) 0xb8000;
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = 0x07;
    }
}

void print_string(const char *str, int row, int col, char color) {
    char *video_memory = (char *) 0xb8000;
    int offset = (row * 80 + col) * 2;
    int i = 0;
    while (str[i] != '\0') {
        video_memory[offset]     = str[i];
        video_memory[offset + 1] = color;
        offset += 2;
        i++;
    }
}

void delay(unsigned long count) {
    for (volatile unsigned long i = 0; i < count; i++) { }
}

void scroll_screen() {
    char *video_memory = (char *) 0xb8000;
    for (int row = 0; row < 24; row++) {
        for (int col = 0; col < 80; col++) {
            int dest = (row * 80 + col) * 2;
            int src  = ((row + 1) * 80 + col) * 2;
            video_memory[dest]     = video_memory[src];
            video_memory[dest + 1] = video_memory[src + 1];
        }
    }
    for (int col = 0; col < 80; col++) {
        int offset = (24 * 80 + col) * 2;
        video_memory[offset]     = ' ';
        video_memory[offset + 1] = 0x07;
    }
}

/* Box draw karta hai VGA text-mode ke special border characters se */
void draw_box(int row, int col, int width, int height, char color) {
    char *video_memory = (char *) 0xb8000;

    /* Corners aur edges ke liye CP437 box-drawing character codes */
    unsigned char top_left = 0xC9, top_right = 0xBB;
    unsigned char bottom_left = 0xC8, bottom_right = 0xBC;
    unsigned char horizontal = 0xCD, vertical = 0xBA;

    for (int c = 0; c < width; c++) {
        int top_offset    = ((row) * 80 + (col + c)) * 2;
        int bottom_offset = ((row + height - 1) * 80 + (col + c)) * 2;
        video_memory[top_offset] = (c == 0) ? top_left : (c == width - 1) ? top_right : horizontal;
        video_memory[top_offset + 1] = color;
        video_memory[bottom_offset] = (c == 0) ? bottom_left : (c == width - 1) ? bottom_right : horizontal;
        video_memory[bottom_offset + 1] = color;
    }

    for (int r = 1; r < height - 1; r++) {
        int left_offset  = ((row + r) * 80 + col) * 2;
        int right_offset = ((row + r) * 80 + (col + width - 1)) * 2;
        video_memory[left_offset] = vertical;
        video_memory[left_offset + 1] = color;
        video_memory[right_offset] = vertical;
        video_memory[right_offset + 1] = color;
    }
}

/* Box ke andar ka poora area ek color se fill karta hai (background ke liye) */
void fill_box(int row, int col, int width, int height, char color) {
    char *video_memory = (char *) 0xb8000;
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            int offset = ((row + r) * 80 + (col + c)) * 2;
            video_memory[offset]     = ' ';
            video_memory[offset + 1] = color;
        }
    }
}

void draw_installer_screen() {
    clear_screen();
    fill_box(2, 10, 60, 18, 0x1F);   /* poora box blue background se fill */
    draw_box(2, 10, 60, 18, 0x1F);   /* phir upar border draw karo */

    print_string("PnC OS Installer Wizard", 4, 22, 0x1F);
    print_string("----------------------------------------", 5, 14, 0x17);

    print_string("Welcome to the PnC OS setup wizard.", 7, 14, 0x17);
    print_string("This wizard will guide you through the", 8, 14, 0x17);
    print_string("installation of PnC OS on your system.", 9, 14, 0x17);

    print_string("PnC OS includes:", 11, 14, 0x1E);
    print_string("- Permutations & Combinations Engine", 12, 16, 0x1E);
    print_string("- Statistical Calculation Tools", 13, 16, 0x1E);
    print_string("- Lightweight Research Environment", 14, 16, 0x1E);
    print_string("Manual For Installation: ", 15 , 16 , 0x1E);
    print_string("( > ) -- Next", 16 , 16 , 0x1E );
    print_string("( < ) -- Cancel", 17 , 16 , 0x1E);
    print_string("( ^ ) -- Pointer Up", 18 , 16 , 0x1E);
    print_string("( v ) -- Pointer Down", 19 , 16 , 0x1E);
    print_string("( Enter ) -- Select", 20 , 16 , 0x1E);

    print_string("[ Cancel ]      [ Next ]", 17, 14, 0x2F);
    print_string("(Keyboard input coming soon)", 19, 14, 0x1B);
}

int current_row = 0;

void print_line(const char *str, char color) {
    if (current_row >= 25) {
        scroll_screen();
        current_row = 24;
    }
    print_string(str, current_row, 0, color);
    current_row++;
    delay(6000000);
}

void kernel_main() {
    clear_screen();

    print_line("[    0.000000] PnC-OS kernel v0.1 (i686) booting...", 0x07);
    print_line("[    0.000012] Command line: root=/dev/pnc0 ro quiet", 0x07);
    print_line("[    0.000034] BIOS-provided physical RAM map:", 0x07);
    print_line("[    0.000041]  BIOS-e820: [mem 0x0000000000000000-0x000000000009fbff] usable", 0x08);
    print_line("[    0.000047]  BIOS-e820: [mem 0x000000000009fc00-0x000000000009ffff] reserved", 0x08);
    print_line("[    0.000053]  BIOS-e820: [mem 0x0000000000100000-0x0000000007ffffff] usable", 0x08);
    print_line("[    0.000102] ACPI: RSDP 0x00000000000F2450 000024 (v02 PNCOS)", 0x08);
    print_line("[    0.000118] ACPI: XSDT 0x000000007FFE1CE0 00006C (v01 PNCOS)", 0x08);
    print_line("[    0.000221] CPU0: PnC-Core detected, family 6 model 158", 0x0B);
    print_line("[    0.000340] Initializing CR0, CR3, paging structures...", 0x0B);
    print_line("[    0.000455] Enabling A20 line................ done", 0x0A);
    print_line("[    0.000512] pci 0000:00:1f.2: [8086:2922] IDE controller", 0x08);
    print_line("[    0.000601] ata0.00: ATA-8: PNC-VDISK, rev 1.0", 0x08);
    print_line("[    0.000700] vga0: VGA text mode 80x25 initialized", 0x0E);
    print_line("[    0.000812] i8042: PS/2 keyboard controller detected", 0x0E);
    print_line("[    0.000920] input: PnC Standard Keyboard as /dev/kbd0", 0x0E);
    print_line("[    0.001034] Freeing unused kernel memory: 128k freed", 0x0D);
    print_line("[    0.001200] devtmpfs: mounted", 0x0D);
    print_line("[    0.001350] VFS: Mounted root (pncfs) on device 0:0", 0x0D);
    print_line("[    0.001500] Loading module: pnc_math.ko............ OK", 0x0A);
    print_line("[    0.001620] Loading module: pnc_combinatorics.ko.... OK", 0x0A);
    print_line("[    0.001710] Loading module: pnc_stats.ko............ OK", 0x0A);
    print_line("[    0.001820] PnC calculation engine initialized", 0x0A);
    print_line("[    0.001900] Starting PnC OS userspace...", 0x0F);
    print_line("", 0x07);
    print_line("Welcome to PnC OS", 0x0F);
    print_line("P N C", 0x0F);
    print_line("", 0x07);
    print_line("Installer Wizard is opening...", 0x0A);

    delay(60000000);   /* thoda ruko taaki message padha ja sake */

    draw_installer_screen();
}
