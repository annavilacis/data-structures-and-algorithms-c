#include "main.h"

void run_game(Session *session){
    GameState *game_state = &(session->current_game_state);

    bool finish_game; 

    do{
        // 1. Print data
        printf("Best score: %d\n", session->best_score);
        print_game_state(game_state);

        // 2. Select a move
        int game_option;
        do{
            print_options(game_state->board);
            printf("Enter a game option: ");
            game_option = read_int(); 
        }while(!is_valid_option(game_option, game_state->board));
        
        // 3.a Quit game
        if(game_option == QUIT_GAME)
            return;
        // 3.b Show best move
        if(game_option == SHOW_BEST_MOVE){
            // ToDo in Lab 4
            continue;
        }

        // 3.c Apply the move
        int score = apply_move_option(game_option, game_state->board);

        // 4. Update scores
        game_state->score += score;
        session->best_score = max(session->best_score, game_state->score);
        
        // 5. Add new number
        finish_game = is_terminal(game_state->board);
        if(!finish_game){
            add_random_number(game_state->board);
            finish_game = is_terminal(game_state->board);
        }

    }while(!finish_game);

    if(is_goal(game_state->board)) 
        printf("You won!!!\n");
    else printf("You lost :-(\n");
    print_game_state(game_state);
}

void new_game(Session *session){
	// LAB 2 - restart session game state before running
	//         the game and pass the session pointer
    restart_session_game_state(session);  // reiniciar estat joc de la sessió abans d'executar el joc
    run_game(session);                    // executa el joc passant punter de la sessió
}

void save_game(Session *session){
    // ToDo in Lab 3
}

void load_game(Session *session){
    // ToDo in Lab 3
}

void resume_game(Session *session){
    // ToDo in Lab 3
}

void print_menu(){
    printf("Menu options:\n");
    printf("\t1. New game.\n");
    printf("\t2. Save game.\n"); 
    printf("\t3. Load game.\n"); 
    printf("\t4. Resume game.\n"); 
    printf("\t5. Exit.\n");  
}


void run(Session *session){
    int option;
    do{
        print_menu();
        do{
            printf("Enter an integer (%d-%d): ", NEW_GAME, EXIT);
            option = read_int();
        }while(option < NEW_GAME || option > EXIT);

        switch (option){
        case NEW_GAME:
            new_game(session);
            break;
        case SAVE_GAME:
            save_game(session);
            break;
        case LOAD_GAME:
            load_game(session);
            break;
        case RESUME_GAME:
            resume_game(session);
            break;
        case EXIT:
            break;
        }
    }while(option != EXIT);
}

int main(){
	// LAB 2 - create a session variable and pass its reference
	//         to initialize the session and run the application
    Session session;         // declarem variable tipus Session anomenada session
    init_session(&session);  // inicialitzem session passant per direcció de memòria

    run(&session);          // executem aplicació principal passant la referència

    return 0;               // indica que el programa s'ha executat correctament
}
