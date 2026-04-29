#include <stdio.h>
#include <libusb-1.0/libusb.h>

int main() {
    libusb_context *ctx = NULL;
    libusb_device **devs;
    int r;
    ssize_t cnt;

    // Initialize the USB library
    r = libusb_init(&ctx);
    if (r < 0) {
        printf("Failed to initialize libusb\n");
        return 1;
    }

    // Get the list of all connected USB devices
    cnt = libusb_get_device_list(ctx, &devs);
    if (cnt < 0) {
        printf("Failed to get device list\n");
        return 1;
    }

    printf("Scanning USB ports... Found %zd devices.\n", cnt);
    printf("----------------------------------------\n");

    // Loop through every device and print its IDs
    for (ssize_t i = 0; i < cnt; i++) {
        struct libusb_device_descriptor desc;
        r = libusb_get_device_descriptor(devs[i], &desc);
        if (r < 0) {
            continue;
        }
        
        printf("Vendor ID: %04x | Product ID: %04x\n", desc.idVendor, desc.idProduct);
        
        // Check if it's a MediaTek device in BootROM/Preloader mode
        if (desc.idVendor == 0x0e8d) {
            printf(" >>> MEDIATEK DEVICE DETECTED! <<<\n");
        }
    }

    printf("----------------------------------------\n");

    // Clean up memory
    libusb_free_device_list(devs, 1);
    libusb_exit(ctx);
    return 0;
}

