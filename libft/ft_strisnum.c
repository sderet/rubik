/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sderet <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2017/11/08 19:01:21 by sderet            #+#    #+#             */
/*   Updated: 2017/11/08 19:02:17 by sderet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_strisnum(char *str)
{
	int	a;
	int	returnvalue;

	a = 0;
	returnvalue = 1;
	while (str[a])
	{
		if (str[a] > '9' || str[a] < '0')
			returnvalue = 0;
		a++;
	}
	return (returnvalue);
}
