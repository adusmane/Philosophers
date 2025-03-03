/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:17 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:20 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste funcții sunt parte dintr-un program care simulează filozofii care 
mănâncă, folosind thread-uri și mutex-uri pentru sincronizare. 
Iată o explicație scurtă a fiecărei funcții:

st_printing:

Această funcție afișează mesaje pe consolă despre acțiunile unui filozof 
(ex: gândire, mâncare), dar doar dacă nu s-a întâmplat un eveniment de moarte 
(verificat cu check_one_death).
Folosește un mutex (data()->mutex.print) pentru a proteja accesul la zona 
de printare, evitând conflictele între thread-uri.
eat_checks:

Verifică dacă filozoful poate mânca, având în vedere că timpul său de a 
mânca poate fi expirat sau că alți filozofi au murit.
Dacă filozoful poate mânca, va încerca să obțină furculițele (prin mutex-uri), 
va mânca (modificând timpul ultimei mese) și apoi va elibera furculițele.
Folosește st_printing pentru a afișa acțiuni precum luarea furculițelor și 
mâncarea.

Key_chekings:

Verifică dacă filozoful are acces la furculițele sale (în mod exclusiv).
Dacă ambele furculițe sunt libere (nu sunt blocate), le va bloca și va 
returna true pentru a permite filozofului să mănânce. Dacă furculițele 
sunt deja ocupate, returnează false.

routine:

Aceasta este rutina principală a fiecărui filozof, care determină comportamentul 
acestuia: gândire, mâncare și somn.
Filozoful își va executa acțiunile în funcție de condițiile de sincronizare și 
de timpul disponibil, și se va opri când moare sau când ajunge la limita de mese.
main:

Este funcția principală a programului, care începe prin a verifica argumentele 
de intrare.
Dacă argumentele sunt corecte, inițializează mutex-urile, creează filozofii și 
le alocă thread-uri, și așteaptă ca toate thread-urile să se termine. 
La final, eliberează mutex-urile.
Sumara logică a programului:
Filozofii încearcă să mănânce folosind mutex-uri pentru a obține furculițele.
Dacă un filozof a mâncat sau a murit, programul va sincroniza accesul la 
resursele comune, folosind funcții precum st_printing, eat_checks, și 
Key_chekings.
Programul asigură că nu există conflicte între filozofi când aceștia își 
împart furculițele sau când trebuie să scrie pe consolă#include "philo.h"
*/

#include "philo.h"

void	st_printing(size_t philo_id, char *str)
{
	pthread_mutex_lock(&data()->mutex.print);
	if (!check_one_death())
		printf("%lld %zu %s\n", time_getting(), philo_id, str);
	pthread_mutex_unlock(&data()->mutex.print);
}

void	eat_checks(t_philo *philo)
{
	usleep(150);
	while (!key_chekings(philo) || philo->last_eat <= time_getting())
	{
		if (philo->last_eat <= time_getting())
		{
			check_all_dead(philo);
			return ;
		}
		if (check_one_death())
			break ;
		usleep(100);
	}
	pthread_mutex_lock(&philo->my.fork);
	st_printing(philo->id, FORK);
	pthread_mutex_lock(&philo->mate->fork);
	st_printing(philo->id, FORK);
	st_printing(philo->id, EATING);
	philo->last_eat = time_getting() + data()->time_to_die;
	msleep(data()->time_to_eat, philo);
	pthread_mutex_unlock(&philo->my.fork);
	pthread_mutex_unlock(&philo->mate->fork);
	pthread_mutex_lock(&data()->mutex.fork);
	philo->my.lock = false;
	philo->mate->lock = false;
	pthread_mutex_unlock(&data()->mutex.fork);
}

bool	key_chekings(t_philo *philo)
{
	if (data()->only_the_one)
		return (false);
	pthread_mutex_lock(&data()->mutex.fork);
	if (!philo->my.lock && !philo->mate->lock)
	{
		philo->my.lock = true;
		philo->mate->lock = true;
		pthread_mutex_unlock(&data()->mutex.fork);
		return (true);
	}
	pthread_mutex_unlock(&data()->mutex.fork);
	return (false);
}

void	*routine(void *param)
{
	t_philo	*philo;

	philo = (t_philo *)param;
	if (!data()->limited_eat)
		return (NULL);
	if (philo->id % 2 == 0)
		msleep(10, philo);
	while (!check_one_death())
	{
		st_printing(philo->id, THINKING);
		if (!check_one_death())
			eat_checks(philo);
		if (philo->eat_number > 0 && data()->limited_eat)
			philo->eat_number--;
		if (philo->eat_number == 0 && data()->limited_eat)
			break ;
		if (!check_one_death())
		{
			st_printing(philo->id, SLEEPING);
		}
		msleep(data()->time_to_sleep, philo);
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	if (ac == 5 || ac == 6)
	{
		if (pars(ac, av))
		{
			set_mutex(INIT);
			init_philo();
			create_philo();
			join_philo();
			set_mutex(DEL);
			return (0);
		}
	}
	write(2, "Error: bad arguments\n", 21);
	return (1);
}
