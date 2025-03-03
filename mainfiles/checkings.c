/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkings.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:04 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:06 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste două funcții sunt folosite pentru a verifica starea morții unui 
filozof într-un program care utilizează pthreads pentru sincronizarea 
firelor de execuție.
Explicație:
check_one_death:
Blocarea mutex-ului death pentru a accesa sigur variabila death.
Dacă death este adevărat (adică un filozof a murit), deblochează 
mutex-ul și returnează true.
Dacă nu, deblochează mutex-ul și returnează false.
check_all_dead:
Blocarea mutex-ului death pentru a verifica dacă toți filozofii au murit.
Dacă nu toți sunt morți (death este fals), setează death la adevărat 
și afișează un mesaj cu filozoful care a murit (folosind mutex-ul print 
pentru a evita conflictele de acces la consolă).
Dacă toți sunt deja morți, deblochează mutex-ul și returnează false.
Ambele funcții sunt folosite pentru a gestiona sincronizarea între 
firele de execuție, asigurându-se că accesul la variabila death 
este exclusiv și corect.
*/

#include "philo.h"

bool	check_one_death(void)
{
	pthread_mutex_lock(&data()->mutex.death);
	if (data()->death == true)
	{
		pthread_mutex_unlock(&data()->mutex.death);
		return (true);
	}
	pthread_mutex_unlock(&data()->mutex.death);
	return (false);
}

bool	check_all_dead(t_philo *philo)
{
	pthread_mutex_lock(&data()->mutex.death);
	if (data()->death == false)
	{
		data()->death = true;
		pthread_mutex_unlock(&data()->mutex.death);
		pthread_mutex_lock(&data()->mutex.print);
		printf("%lld %zu %s\n", time_getting(), philo->id, DIED);
		pthread_mutex_unlock(&data()->mutex.print);
		return (true);
	}
	pthread_mutex_unlock(&data()->mutex.death);
	return (false);
}
