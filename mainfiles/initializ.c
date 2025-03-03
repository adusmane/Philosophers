/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializ.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:11 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:13 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste funcții sunt folosite într-un program care simulează filozofii
care mănâncă, folosind thread-uri și mutex-uri pentru sincronizare.
Iată o explicație pe scurt a fiecărei funcții:

join_philo:

Așteaptă terminarea fiecărui thread al filozofilor (folosind pthread_join).
Parcurge lista de filozofi și așteaptă ca fiecare thread să termine
înainte de a trece la următorul.
create_philo:

Creează un thread pentru fiecare filozof, inițializând timpul la care
a mâncat ultima dată și apelând funcția routine (care reprezintă
comportamentul unui filozof).
Fiecare filozof primește un thread și un timp inițializat pentru
a începe simularea.

set_mutex:

Inițializează sau distruge mutex-urile necesare pentru sincronizarea
între filozofi.
Mutex-urile sunt folosite pentru gestionarea morții (death),
afișarea pe ecran (print), timpul ultimei mese (last_eat), și pentru
gestionarea furculițelor (fork).
Dacă action este INIT, inițializează mutex-urile pentru furculițele
fiecărui filozof. Dacă action este DEL, distruge aceste mutex-uri.

init_philo:

Inițializează filozofii, atribuindu-le un ID, numărul maxim de mese
(eat_number) și un partener cu care împart furculițele.
Dacă este configurată o limită de mese pentru fiecare filozof,
setează acest flag și configurează filozoful pentru a mânca de un
număr limitat de ori.
În general, aceste funcții gestionează crearea și sincronizarea
filozofilor, creând thread-uri și mutex-uri pentru a asigura execuția
corectă a programului multithreaded.
*/

#include "philo.h"

void	join_philo(void)
{
	size_t	k;

	k = 0;
	while (k < data()->number_of_philo)
	{
		pthread_join(data()->philo[k].thread, NULL);
		k++;
	}
}

void	create_philo(void)
{
	size_t	m;

	m = 0;
	while (m < data()->number_of_philo)
	{
		data()->philo[m].last_eat = time_getting() + data()->time_to_die;
		pthread_create(&data()->philo[m].thread, NULL, routine,
			&data()->philo[m]);
		m++;
	}
}

void	set_mutex(int action)
{
	size_t	n;

	n = 0;
	pthread_mutex_init(&data()->mutex.death, NULL);
	pthread_mutex_init(&data()->mutex.print, NULL);
	pthread_mutex_init(&data()->mutex.last_eat, NULL);
	pthread_mutex_init(&data()->mutex.fork, NULL);
	while (n < data()->number_of_philo)
	{
		if (action == INIT)
			pthread_mutex_init(&data()->philo[n].my.fork, NULL);
		else if (action == DEL)
			pthread_mutex_destroy(&data()->philo[n].my.fork);
		n++;
	}
}

void	init_philo(void)
{
	size_t	w;

	w = 0;
	if (data()->max_eat > 0)
		data()->limited_eat = true;
	if (data()->number_of_philo == 1)
		data()->only_the_one = true;
	while (w < data()->number_of_philo)
	{
		data()->philo[w].id = w + 1;
		data()->philo[w].eat_number = data()->max_eat;
		if (w != data()->number_of_philo - 1)
			data()->philo[w].mate = &data()->philo[w + 1].my;
		else
			data()->philo[w].mate = &data()->philo[0].my;
		w++;
	}
}
