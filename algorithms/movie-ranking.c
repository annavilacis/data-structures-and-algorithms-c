#include <stdio.h>
#include <string.h>     
#include <stdlib.h>     //per impelementar qsort

#define MAX_MOVIES 12   //num max de pelis permeses

//struct categories pelis
typedef enum {
    ACTION, ADVENTURE, ANIMATION, COMEDY, DOCUMENTARY, DRAMA, FANTASY, HORROR, SCIFI, INVALID   //incluim INVALID per si s'introdueix una categoria no vàlida
} Category;

//array noms categories per comparar
const char *category_names[] = {
    "Action", "Adventure", "Animation", "Comedy", "Documentary", "Drama", "Fantasy", "Horror", "SciFi"
};

//struct info pelis
typedef struct {
    char name[20];
    Category category1;
    Category category2;
    int score;
} Movie;

//funció per obtenir una categoria a partir de txt
Category get_from_string(char category_name[]) {
    for (int i = 0; i < 9; i++) {
        if (strcmp(category_name, category_names[i]) == 0)
            return (Category)i;
    }
    return INVALID;
}

//funció per actualitzar puntuació en funció de la categoria votada
void voting(Category c, Movie *movies, int num_movies) {
    for (int i = 0; i < num_movies; i++) {
        if (movies[i].category1 == c || movies[i].category2 == c) {
            movies[i].score++;
        }
    }
}

//imprimeix per pantalla el nom i la puntuació la de peli
void print_movie(Movie m) {
    printf("%s %d\n", m.name, m.score * 10);
}

//compara pelis
int compare_movies(const void *a, const void *b) {
    Movie *m1 = (Movie *)a;
    Movie *m2 = (Movie *)b;
    
    if (m1->score != m2->score) {
        return m2->score - m1->score; //ordre descendent per puntuació
    }
    return strcmp(m1->name, m2->name); //si hi ha empat en puntuació, s'ordena alfabèticament
}

//ordena i mostra 5 millors pelis
void top_5_movies(Movie *movies, int num_movies) {
    qsort(movies, num_movies, sizeof(Movie), compare_movies);   //utilitzem funció d'una llibreria específica per poder ordenar les pelis (la implementació ja "esta feta")
    printf("Top-5 movies:\n");
    for (int i = 0; i < (num_movies < 5 ? num_movies : 5); i++) {
        print_movie(movies[i]);
    }
}

int main() {
    int M, V;   //num pelis, num vots
    scanf("%d", &M);
    Movie movies[MAX_MOVIES];   //array per emmagatzemar pelis

    for (int i = 0; i < M; i++) {
        char cat1[20], cat2[20];
        scanf("%s %s %s", movies[i].name, cat1, cat2);  //introduir nom i categories peli
        movies[i].category1 = get_from_string(cat1);    //converteix strings a categories
        movies[i].category2 = get_from_string(cat2);
        movies[i].score = 0;    //inicialitzem puntuació a 0
    }
    
    scanf("%d", &V);        //introduir num vots
    for (int i = 0; i < V; i++) {
        char vote_category[20];
        scanf("%s", vote_category);     //introduir categoria votada
        Category voted_category = get_from_string(vote_category);
        if (voted_category != INVALID) {
            voting(voted_category, movies, M);  //actualitzar puntuacions
        }
    }
    
    top_5_movies(movies, M);    //mostrar 5 millors pelis
    
    return 0;
}
