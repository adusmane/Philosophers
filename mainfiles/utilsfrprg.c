/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilsfrprg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 07:58:49 by cdusmane          #+#    #+#             */
/*   Updated: 2025/03/03 07:58:52 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*Aceste funcții sunt utilizate pentru manipularea și procesarea șirurilor 
de caractere, inclusiv pentru a verifica și a converi valori de tip șir de 
caractere într-un număr întreg. Iată o explicație pe scurt a fiecărei funcții:

ft_strlen:

Calculează lungimea unui șir de caractere, adică numărul de caractere până 
la caracterul nul ('\0').
Dacă șirul este NULL, returnează 0.

ft_isspace:

Verifică dacă un caracter dat este un caracter de spațiu sau unul dintre 
aracterele de spațiu control (ex: tab, newline).
Returnează 1 dacă caracterul este un caracter de spațiu sau un caracter de 
control, altfel returnează 0.

ft_isdigit:

Verifică dacă un caracter dat este o cifră între '0' și '9'.
Returnează 1 dacă caracterul este o cifră, altfel returnează 0.

check:

Convertește un șir de caractere într-un număr întreg, luând fiecare caracter 
numeric și construind valoarea acestuia (similar cu funcția atoi standard).
Începe de la indexul u și procesează toate caracterele numerice din șir.

ft_atoi:

Convertește un șir de caractere într-un număr întreg, gestionând semnul și 
ignorând spațiile albe de la începutul șirului.
Dacă șirul începe cu un semn + sau -, îl ține în seamă, iar apoi folosește 
funcția check pentru a converti restul șirului numeric într-un număr întreg.

Pe scurt:
ft_strlen calculează lungimea unui șir de caractere.
ft_isspace verifică dacă un caracter este un caracter de spațiu sau control.
ft_isdigit verifică dacă un caracter este o cifră.
check convertește un șir numeric într-un număr întreg.
ft_atoi convertește un șir de caractere într-un număr întreg, ținând cont de 
semn și ignorând spațiile.
*/

#include <philo.h>

size_t	ft_strlen(const char *str)
{
	size_t	f;

	f = 0;
	if (!str)
		return (0);
	while (str[f])
		f++;
	return (f);
}

int	ft_isspace(int v)
{
	if (v == '\t' || v == '\n' || v == '\f' || v == '\r' || v == '\v'
		|| v == ' ')
		return (1);
	return (0);
}

int	ft_isdigit(int q)
{
	if (q >= '0' && q <= '9')
		return (1);
	return (0);
}

static int	check(char *str, int u)
{
	int	res;

	res = 0;
	while (ft_isdigit(str[u]) == 1)
	{
		res = res * 10 + str[u] - '0';
		u++;
	}
	return (res);
}

int	ft_atoi(const char *str)
{
	int	sgn;
	int	t;

	sgn = 1;
	t = 0;
	if (!str)
		return (0);
	while (ft_isspace(str[t]) == 1)
		t++;
	if (str[t] == '-')
	{
		sgn = -1;
		t++;
	}
	else if (str[t] == '+')
	{
		sgn = 1;
		t++;
	}
	return (check((char *)str, t) * sgn);
}
