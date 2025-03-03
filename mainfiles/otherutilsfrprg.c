/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   otherutilsfrprg.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:27 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:31 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste funcții sunt utilizate pentru gestionarea timpului, conversia 
șirurilor de caractere în numere și gestionarea datelor comune într-un 
program care simulează filozofii care mănâncă. Iată o explicație pe scurt a 
fiecărei funcții:

checkings:

Funcția convertește un șir de caractere într-un număr întreg, parcurgând 
fiecare caracter și transformându-l într-un număr.
Se folosește pentru a verifica și convertește o parte a unui șir care conține 
doar cifre.

ft_atoli:

Convertește un șir de caractere într-un număr întreg (long int), similar cu 
funcția atoi din standardul C, dar acceptă și semnul + și -.
Ignoră spațiile albe la începutul șirului și gestionează semnul numărului.
Apelează funcția checkings pentru a obține valoarea numerică reală.
data:

Returnează o referință statică către structura t_data, care conține datele 
comune ale programului (probabil pentru a păstra starea filozofilor și alte 
informații globale).
Funcția utilizează un pointer static pentru a menține o instanță unică a 
structurii `t_data pe întreaga durată a programului.

msleep:

Simulează o pauză de somn pentru un filozof.
Dacă timpul de mâncare al filozofului (last_eat) este mai mic decât timpul 
curent plus durata somnului, funcția va aștepta până când acesta poate dormi, 
respectând condițiile de moarte a filozofilor.
Folosește usleep pentru a pune thread-ul în pauză și verifică dacă toți 
filozofii au murit folosind check_all_dead.
time_getting:

Returnează timpul curent în milisecunde de la o referință de început.
Se folosește de gettimeofday pentru a obține timpul curent (secunde și 
microsecunde) și îl returnează într-un tip personalizat t_time.

Pe scurt:
ft_atoli convertește un șir de caractere într-un număr întreg.
msleep pune filozoful în pauză pentru o perioadă specificată, 
verificând condițiile de moarte.
time_getting obține timpul curent.
data furnizează o referință globală pentru datele comune ale programului.
Aceste funcții ajută la gestionarea timpului și a conversiilor de date, 
esențiale pentru simularea filozofilor care mănâncă și pentru 
sincronizarea între firele de execuție (thread-uri).
*/

#include "philo.h"

static long int	checkings(char *str, long int r)
{
	long int	res;

	res = 0;
	while (ft_isdigit(str[r]) == 1)
	{
		res = res * 10 + str[r] - '0';
		r++;
	}
	return (res);
}

long int	ft_atoli(const char *str)
{
	int			sgn;
	long int	a;

	sgn = 1;
	a = 0;
	if (!str)
		return (0);
	while (ft_isspace(str[a]) == 1)
		a++;
	if (str[a] == '-')
	{
		sgn = -1;
		a++;
	}
	else if (str[a] == '+')
	{
		sgn = 1;
		a++;
	}
	return (checkings((char *)str, a) * sgn);
}

t_data	*data(void)
{
	static t_data	dt;

	return (&dt);
}

void	msleep(t_time duration, t_philo *philo)
{
	t_time	start;

	start = time_getting();
	if (philo->last_eat < start + duration && !check_one_death())
	{
		usleep((philo->last_eat - start) * 1000);
		check_all_dead(philo);
	}
	else
	{
		usleep(duration * 900);
		while (time_getting() < duration + start)
			;
	}
}

t_time	time_getting(void)
{
	static struct timeval	start = {-1, -1};
	struct timeval			real_time;

	if (start.tv_sec == -1 && start.tv_usec == -1)
		gettimeofday(&start, NULL);
	gettimeofday(&real_time, NULL);
	return ((real_time.tv_sec * 1000 - start.tv_sec * 1000) + real_time.tv_usec
		/ 1000 - start.tv_usec / 1000);
}
