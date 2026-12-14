#include <stdio.h>
/* in the browser there is no "cls": we print a form feed, the page clears on it */
int wasm_system(const char *cmd) { (void)cmd; printf("\f"); fflush(stdout); return 0; }
/* in the browser stdout is not a terminal, so we make it unbuffered:
   prompts like "Packet ID: " appear before the program waits for input */
__attribute__((constructor)) static void unbuffered(void) { setvbuf(stdout, NULL, _IONBF, 0); }
