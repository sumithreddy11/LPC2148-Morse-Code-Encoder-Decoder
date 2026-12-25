#ifndef SPEAKER_H
#define SPEAKER_H

#define MORSE_UNIT_MS 100U
void speaker_init(void);
void speaker_play_morse(const char *code);

#endif
