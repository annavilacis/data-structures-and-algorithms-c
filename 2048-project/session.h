#ifndef _SESSION_H_
#define _SESSION_H_ 

#include "game.h"

/// LAB 2 - declare Session data structure
typedef struct {                        // definim estructura
    GameState current_game_state;       // estat actual
    int best_score;                     // millor puntuació 
} Session;
/// LAB 2 - functions
void init_session(Session *session);    // declarem i inicialització funció

void restart_session_game_state(Session *session); //reiniciem estat joc

#endif
