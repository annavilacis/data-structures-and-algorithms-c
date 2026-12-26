#include <stdio.h>

#define N_MOVIES 10
#define DAY_WEEK 7
#define SIZE 30

// Create the Movie data structure
typedef struct{
	char name[SIZE];
	int date;
	double price;
} Movie;

// Return the most expensive movie in *movies for that week
Movie* most_expensive(Movie *movies, int num_movies, int week){
	Movie *most_expensive_movie=NULL;
	double maximum_price= -1.0; 
	for(int i=0; i<num_movies; i++){
		if((movies[i].date-1)/7==week){ 
			if(movies[i].price>maximum_price){ 
				maximum_price=movies[i].price;
				most_expensive_movie = &movies[i]; 
			}
		}
	}
	return most_expensive_movie; 
}

// Return the total cost for that week
double total_week_cost(Movie*movies, int num_movies, int week){
	double week_price=0.0; 
	for(int i=0; i<num_movies; i++){ 
		if(movies[i].date>=(week*DAY_WEEK+1)&&movies[i].date<=((week+1)*DAY_WEEK)){
			week_price+=movies[i].price; 
		}
	}
	return week_price;
}

// Return the total cost spend in *movies
double total_cost_movies(Movie *movies, int n_movies){
	double total_price=0; 
	for(int i=0; i<n_movies; i++){
		total_price+=movies[i].price;
	}
	return total_price;
}

int main(){
	// (a) Initialization
	Movie movies[N_MOVIES] = {
		{"King kong", 6, 2.13},
		{"The beauty and the beast", 10, 1.94},
		{"Pride and prejudice", 14, 1.27},
		{"Fight club", 19, 0.95},
		{"Titanic", 21, 1.40},
		{"The Good, the Bad and the Ugly", 23, 0.33},
		{"Her", 23, 2.05},
		{"Terminator 2", 25, 0.81},
		{"Enigma", 28, 1.40},
		{"Inception", 31, 2.79}
	};
	
	// (b) & (c) Print weekly cost and the most expensive movie in that week
	int num_weeks = ((31+6)/7);
	for(int week=0; week<num_weeks; ++week){
		printf("Week #%d\n", week+1);
		printf("Weekly cost = %.2lf€\n", total_week_cost(movies, N_MOVIES, week));
		Movie *m = most_expensive(movies, N_MOVIES, week);
		if(m != NULL)
			printf("Most expensive movie = %s\n", m->name);
	}
	// (c) Print total cost
	printf("Total cost = %.2lf€\n", total_cost_movies(movies, N_MOVIES));
}

// No he tingut temps de comentar les línies!!