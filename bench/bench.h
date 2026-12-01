/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adesmet <adesmet@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 12:00:00 by adesmet           #+#    #+#             */
/*   Updated: 2026/11/05 12:00:00 by adesmet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BENCH_H
# define BENCH_H

# include "push_swap.h"

void		put_str(const char *s);
void		put_nbr(long n);
void		put_disorder(double disorder);
const char	*strategy_name(t_strategy strategy);
const char	*strategy_complexity(t_strategy strategy);
void		merge_counts(t_count *dst, t_count *src);
int			get_total_operations(t_count *count);
void		print_bench(t_strategy strategy, double disorder, t_count *count);

#endif
