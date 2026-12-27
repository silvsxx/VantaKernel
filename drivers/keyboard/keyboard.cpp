#include "drivers/keyboard/keyboard.h"
#include "kt/kt.h"

static volatile char key_buffer[256];
static volatile int kb_head = 0, kb_tail = 0;

static const char scancode_map[128] = {
    0,0,'1','2','3','4','5','6','7','8','9','0','-','=',0,0,
    'q','w','e','r','t','y','u','i','o','p','[',']',0,0,'a','s',
    'd','f','g','h','j','k','l',';','\'','`',0,0,'z','x','c','v',
    'b','n','m',',','.','/',0,0,0,' ',0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.'
};

void keyboard_init(void) {
    unsigned char mask;
    __asm__ volatile("inb $0x21, %0" : "=a"(mask));
    mask &= ~(1 << 1);
    __asm__ volatile("outb %0, $0x21" : : "a"(mask));
}

void keyboard_isr(void) {
    unsigned char sc;
    __asm__ volatile("inb $0x60, %0" : "=a"(sc));
    if (sc < 128 && scancode_map[sc]) {
        key_buffer[kb_head] = scancode_map[sc];
        kb_head = (kb_head + 1) % 256;
    }
}

char keyboard_getchar(void) {
    if (kb_head == kb_tail) return 0;
    char c = key_buffer[kb_tail];
    kb_tail = (kb_tail + 1) % 256;
    return c;
}

int keyboard_available(void) { return kb_head != kb_tail; }
