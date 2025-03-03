/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:57:46 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:57:53 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*pentru un program în care mai mulți filozofi simulează comportamente de
mâncare,
gândire și dormit. Iată o explicație pe scurt a componentelor principale ale
fișierului:

Definiții și macrouri:
#define INIT 0 și #define DEL 1: Sunt folosite pentru a indica acțiunile de
inițializare și distrugere în funcțiile care manipulează mutexurile.
Mesaje (e.g., FORK, EATING): Mesaje predefinite pentru acțiunile filozofilor
(ex. "a luat o furculiță", "mănâncă", "doarme", "gândește", "a murit").

Tipuri de date:
t_time: Definirea unui tip personalizat pentru timpul în milisecunde
(folosind long long int).

Structuri de date:
t_fork: Reprezintă o furculiță cu un mutex și o variabilă de blocare (lock).
t_mutex: Contine mutexuri pentru sincronizarea operațiunilor legate de:
imprimarea mesaje, verificarea morții, ultimul timp de masă și furculițele.
t_philo: Reprezintă un filozof, care include:
my: Furculița proprie.
mate: Furculița partenerului.
thread: Firul de execuție al filozofului.
id: ID-ul filozofului.
eat_number: Numărul de mese pe care le mai poate consuma (dacă există o
limită).
last_eat: Timpul ultimei mese.
t_data: Structura principală care conține toate informațiile globale ale
programului:

Numărul de filozofi, timpul necesar pentru a mânca, timpul până la moarte,
timpul pentru a dormi, limita de mese și starea programului (dacă este
activă sau dacă un filozof a murit).

Funcții:
ft_strlen: Calculează lungimea unui șir de caractere.
flt_finding: Verifică dacă un șir conține o subsecvență specificată.
pars: Procesează argumentele din linia de comandă și le convertește în
variabile de tip corect.
data: Returnează un pointer la structura globală t_data.
ft_atoi: Convertește un șir de caractere într-un număr întreg.
time_getting: Obține timpul curent.
routine: Funcția care definește comportamentul filozofilor (mâncare,
gândire, dormit).
st_printing: Imprimă mesaje pentru filozofi (acțiuni).
msleep: Funcție de sleep personalizată care ține cont de timpul curent.
ft_atoli: Convertește un șir într-un număr întreg lung.
Key_chekings: Verifică dacă filozoful poate lua furculițele (în funcție
de blocajele de mutex).
ft_isspace: Verifică dacă un caracter este un caracter de spațiu.
ft_isdigit: Verifică dacă un caracter este o cifră.

Funcții pentru inițializare și manipulare a filozofilor:
join_philo: Așteaptă ca toți filozofii să termine execuția.
create_philo: Creează firele de execuție pentru fiecare filozof.
set_mutex: Inițializează sau distruge mutexurile.
init_philo: Inițializează filozofii, le atribuie ID-uri și configurează
partenerii pentru fiecare filozof.

Funcții de verificare:
check_one_death: Verifică dacă un filozof a murit.
check_all_dead: Verifică dacă toți filozofii au murit.

Concluzie:
Acest fișier header definește structuri și funcții pentru un program
care simulează filozofii care mănâncă, dorm și gândesc în paralel,
folosind mutexuri pentru sincronizare și gestionarea morții sau a
limitelor de mese.
*/

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define INIT 0
# define DEL 1

# define FORK "has taken a fork"
# define EATING "is eating"
# define SLEEPING "is sleeping"
# define THINKING "is thinking"
# define DIED "died"

typedef long long int	t_time;

typedef struct s_fork
{
	pthread_mutex_t		fork;
	bool				lock;
}						t_fork;

typedef struct s_mutex
{
	pthread_mutex_t		print;
	pthread_mutex_t		death;
	pthread_mutex_t		last_eat;
	pthread_mutex_t		fork;
}						t_mutex;

typedef struct s_philo
{
	t_fork				my;
	t_fork				*mate;
	pthread_t			thread;
	size_t				id;
	int					eat_number;
	t_time				last_eat;

}						t_philo;

typedef struct s_data
{
	size_t				number_of_philo;
	t_time				time_to_eat;
	t_time				time_to_die;
	t_time				time_to_sleep;
	size_t				max_eat;
	bool				death;
	bool				limited_eat;
	bool				only_the_one;
	t_philo				philo[200];
	t_mutex				mutex;
}						t_data;

size_t					ft_strlen(const char *str);
int						flt_finding(char *str, char *flt);
bool					pars(int acgu, char **avgu);
t_data					*data(void);
int						ft_atoi(const char *str);
t_time					time_getting(void);
void					*routine(void *param);
void					st_printing(size_t philo_id, char *str);
void					msleep(t_time duration, t_philo *philo);
long int				ft_atoli(const char *str);
bool					key_chekings(t_philo *philo);
int						ft_isspace(int v);
int						ft_isdigit(int q);

// init

void					join_philo(void);
void					create_philo(void);
void					set_mutex(int action);
void					init_philo(void);

// checks

bool					check_one_death(void);
bool					check_all_dead(t_philo *philo);

#endif
