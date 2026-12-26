#include "session.h"


void init_session(Session *session){
	// @brief Set the best score of the session to 0 and restarts
	//        the session game state
	// @Returns: nothing
    session->best_score = 0;				// establim la millor puntuació a 0
    restart_session_game_state(session);	// reinicia estat joc
}

void restart_session_game_state(Session *session){
	// @brief Initializes the current game state of the session
	// @Returns: nothing
    init_game_state(&(session->current_game_state));	// inicialitza estat joc
}
