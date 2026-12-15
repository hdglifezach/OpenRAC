#include "common.h"

typedef struct {
    s32 stream;
    u8 *entries;
    s32 write_index;
    s32 count;
    s32 capacity;
} Queue_004F2268;
void func_004F2268(volatile Queue_004F2268 *queue, s32 stream, u8 *entries, s32 capacity) {
    s32 index = 0;
    queue->count = 0;
    queue->stream = stream;
    do { queue->entries = entries; queue->capacity = capacity; } while (0);
    queue->write_index = 0;
    if (capacity > 0) {
        do {
            *(s32 *)(index * 0x27E40 + (s32)queue->entries) = 0;
            *(s32 *)(index * 0x27E40 + (s32)queue->entries + 4) = index;
            index++;
        } while (index < capacity);
    }
}
