#include "philo.h"

void	destroy_mutexes(t_program *program)
{
	int	i;

	if (program->forks)
	{
		i = 0;
		while (i < program->philo_count)
		{
			pthread_mutex_destroy(&program->forks[i]);
			i++;
		}
		free(program->forks);
	}
	pthread_mutex_destroy(&program->write_lk);
	pthread_mutex_destroy(&program->dead_lk);
	pthread_mutex_destroy(&program->meal_lk);
}

void	cleanup_program(t_program *program)
{
	destroy_mutexes(program);
	if (program->philos)
		free(program->philos);
}
