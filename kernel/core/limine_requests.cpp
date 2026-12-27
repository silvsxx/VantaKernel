#include "boot/limine/include/limine.h"

/* Limine protocol base revision 6 (supported by Limine 12.x). */
__attribute__((used, section(".limine.reqs")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

/* Request structures (8-byte aligned, scanned by the bootloader). */
__attribute__((used, section(".limine.reqs")))
static volatile struct limine_bootloader_info_request bootloader_info_request = {
    .id = LIMINE_BOOTLOADER_INFO_REQUEST_ID,
    .revision = 0,
    .response = nullptr,
};

__attribute__((used, section(".limine.reqs")))
volatile struct limine_mp_request mp_request = {
    .id = LIMINE_MP_REQUEST_ID,
    .revision = 0,
    .response = nullptr,
    .flags = 0,
};

__attribute__((used, section(".limine.reqs")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine.reqs")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;
