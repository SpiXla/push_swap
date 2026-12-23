/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aait-bih <aait-bih@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 16:40:08 by aait-bih          #+#    #+#             */
/*   Updated: 2026/12/23 16:59:44 by aait-bih         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Measures disorder in the initial stack using the project percentage formula.
*/

#include "push_swap.h"
#include <stdio.h>
double    compute_disorder(t_stack a)
{
    double mistakes = 0;
    double total_pairs = 0;
    size_t i = 0;
    while (i < a.size - 1)
    {
        size_t j = i + 1;
        while (j < a.size - 1)
        {
            total_pairs++;
            if (stack_at(&a, i)->value > stack_at(&a, j)->value)
                mistakes++;
            j++;
        }
        
        i++;
    }
    return (mistakes / total_pairs);   
}
