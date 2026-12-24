#ifndef DECODE_FAIL_H
#define DECODE_FAIL_H

/* Called by a decoder when a field of the current packet cannot be decoded.  Does not return: control goes back to
 * S_D_V_decode (host.c), which reports the packet as unsupported and returns, so the caller continues with the next
 * packet.  Outside S_D_V_decode it ends the program with exit code 65. */
#ifdef __GNUC__
__attribute__((noreturn))
#endif
void decode_fail(void);

#endif
