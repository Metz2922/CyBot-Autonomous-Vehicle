#include "open_interface.h"
#include "music.h"

/// Load three songs onto the iRobot
/**
 * Before calling this method, be sure to initialize the open interface by calling:
 *
 *   oi_t* sensor = oi_alloc();
 *   oi_init(sensor);
 *
 */
void load_songs() {

    // Notes: oi_load_song takes four arguments
    // arg1 - an integer from 0 to 16 identifying this song
    // arg2 - an integer that indicates the number of notes in the song (if greater than 16, it will consume the next song index's storage space)
    // arg3 - an array of integers representing the midi note values (example: 60 = C, 61 = C sharp)
    // arg4 - an array of integers representing the duration of each note (in 1/64ths of a second)
    //
    // For a note sheet, see page 12 of the iRobot Creat Open Interface datasheet

    unsigned char fightsongNumNotes1 = 16;
   // unsigned char fightsongNumNotes6 = 1;
    unsigned char fightsongNotes1[16] = {58, 60, 62, 63, 62, 60, 62, 55, 54, 55, 51, 50, 51, 53, 51, 50};
//    unsigned char fightsongNotes2[16] = {48, 56,  0, 60, 62, 63, 65, 63, 62, 60, 56, 55, 56,  0, 52, 53};
//    unsigned char fightsongNotes3[16] = {55, 53, 55, 56, 58, 58, 58, 58, 58, 58, 58, 60, 62, 63, 62, 60};
//    unsigned char fightsongNotes4[16] = {62, 55, 54, 55, 51, 50, 51, 53, 51, 63, 65, 60, 63, 60, 63, 60};
//    unsigned char fightsongNotes5[16] = {59, 60, 65, 63, 62, 60, 63, 62, 63, 58, 57, 58, 59, 60,  0, 62};
//    unsigned char fightsongNotes6[1] = {63};
    unsigned char fightsongDuration1[16] = {14, 14, 14, 28, 28, 28, 28, 14, 14, 42, 14, 14, 14, 28, 28, 28};
//    unsigned char fightsongDuration2[16] = {28, 56, 14, 14, 14, 14, 28, 28, 28, 28, 14, 14, 42, 14, 14, 14};
//    unsigned char fightsongDuration3[16] = {28, 28, 28, 28, 14,  7,  7, 14, 14, 14, 14, 14, 14, 28, 28, 28};
//    unsigned char fightsongDuration4[16] = {28, 14, 14, 42, 14, 14, 14, 28, 28, 28, 28, 14, 28, 14, 14, 14};
//    unsigned char fightsongDuration5[16] = {14, 14, 28, 28, 28, 28, 14, 14, 28, 14, 14, 14, 14, 28, 28, 56};
//    unsigned char fightsongDuration6[1] = {56};
    oi_loadSong(FIGHT_SONG1, fightsongNumNotes1, fightsongNotes1, fightsongDuration1);
//    oi_loadSong(FIGHT_SONG2, fightsongNumNotes1, fightsongNotes2, fightsongDuration2);
//    oi_loadSong(FIGHT_SONG3, fightsongNumNotes1, fightsongNotes3, fightsongDuration3);
//    oi_loadSong(FIGHT_SONG4, fightsongNumNotes1, fightsongNotes4, fightsongDuration4);
//    oi_loadSong(FIGHT_SONG5, fightsongNumNotes1, fightsongNotes5, fightsongDuration5);
//    oi_loadSong(FIGHT_SONG6, fightsongNumNotes6, fightsongNotes6, fightsongDuration6);
}
