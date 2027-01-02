#ifndef BLUEJOULE_UUID_H
#define BLUEJOULE_UUID_H

/* Little-endian 0000b1xx-0000-1000-8000-00805f9b34fb. */
#define BJ_UUID_SUFFIX "\x5f\x80\x00\x00\x80\x00\x10\x00\x00"
#define BJ_UUID(id) "\xfb\x34\x9b" BJ_UUID_SUFFIX id "\xb1\x00\x00"
#define BJ_SERVICE_AD "\x11\x07" BJ_UUID("\x00")

#endif

