/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsg.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:36 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:38 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste funcții sunt folosite pentru a verifica argumentele din linia de 
comandă și pentru a le procesa, asigurându-se că valorile introduse sunt corecte 
și valide pentru programul care simulează filozofii care mănâncă. 
Iată o explicație pe scurt a fiecărei funcții:

flt_finding:

Căută o subsecvență (șir de caractere) flt în șirul str.
Dacă găsește toată secvența flt în str, returnează 1. Dacă nu găsește 
subsecvența, returnează 0.
Funcția este folosită pentru a verifica dacă un șir conține doar caractere 
numerice (adică nu sunt permise alte caractere).

max_min_arg:

Verifică dacă valorile argumentelor sunt în limitele permise.
Dacă numărul de filozofi este mai mare decât 200 sau dacă vreuna 
dintre valorile time_to_die, time_to_eat, sau time_to_sleep este mai 
mică decât 60, returnează false, semnalând o eroare.
Returnează true dacă toate valorile sunt valide.

pars:

Funcția principală pentru procesarea argumentelor din linia de comandă.
Verifică dacă numărul de argumente este corect și convertește fiecare 
argument într-o valoare întreagă folosind ft_atoi.
Verifică dacă fiecare argument este valid (numai cifre și nu depășește 
valoarea maximă permisă).
După ce sunt procesate argumentele, apelează funcția max_min_arg pentru 
a verifica dacă valorile sunt în limitele permise.
Dacă argumentele sunt valide, returnează true, altfel returnează false.

Pe scurt:
flt_finding caută un șir într-un alt șir și returnează 1 dacă îl găsește, 
0 altfel.
max_min_arg verifică dacă argumentele sunt în limitele valide (ex: 
numărul de filozofi nu trebuie să fie mai mare de 200).
pars procesează argumentele din linia de comandă și validează valorile, 
asigurându-se că sunt corecte și respectă limitele impuse.
*/

#include "philo.h"

int	flt_finding(char *str, char *flt)
{
	size_t	x;
	size_t	y;

	x = 0;
	if (!str || !flt)
		return (-1);
	while (str[x])
	{
		y = 0;
		while (flt[y])
		{
			if (str[x] == flt[y])
				break ;
			y++;
		}
		if (y == ft_strlen(flt))
			return (1);
		x++;
	}
	return (0);
}

static bool	max_min_arg(void)
{
	if (data()->number_of_philo > 200)
		return (false);
	if (data()->time_to_die < 60)
		return (false);
	if (data()->time_to_eat < 60)
		return (false);
	if (data()->time_to_sleep < 60)
		return (false);
	return (true);
}

bool	pars(int acgu, char **avgu)
{
	int	p;

	p = 0;
	if (acgu != 6)
		data()->max_eat = -1;
	while (avgu[++p])
	{
		if (ft_atoli(avgu[p]) > INT_MAX)
			return (false);
		else if (flt_finding(avgu[p], "0123456789"))
			return (false);
		if (p == 1)
			data()->number_of_philo = ft_atoi(avgu[p]);
		else if (p == 2)
			data()->time_to_die = ft_atoi(avgu[p]);
		else if (p == 3)
			data()->time_to_eat = ft_atoi(avgu[p]);
		else if (p == 4)
			data()->time_to_sleep = ft_atoi(avgu[p]);
		else if (p == 5)
			data()->max_eat = ft_atoi(avgu[p]);
	}
	if (!max_min_arg())
		return (false);
	return (true);
}
