/* Files, SC3.EXE 0x6AB20-0x6ABAF: handle_set_buffer. file_buf[n] is stored, tested and passed
   to setvbuf as file_buf[n] (no local), which keeps the buffer in edi as in the original. */
#include "files.h"

void handle_set_buffer(int n, unsigned size)
{
    if (file_table[n] == 0)
        return;
    if (file_buf[n])
        free(file_buf[n]);
    file_buf[n] = low_alloc(size);
    if (file_buf[n] == 0) {
        setvbuf(file_table[n], file_small_buf[n], _IOFBF, 16);
        return;
    }
    setvbuf(file_table[n], file_buf[n], _IOFBF, size);
    ptr_set_owner(file_buf[n], 4);
}
