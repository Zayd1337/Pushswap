#include "philo.h"

void	destroy_mutexes(t_program *program)
{
	int	i;

	if (program->forks && program->forks_init > 0)
	{
		i = 0;
		while (i < program->forks_init)
		{
			pthread_mutex_destroy(&program->forks[i]);
			i++;
		}
		free(program->forks);
	}
	if (program->write_init)
		pthread_mutex_destroy(&program->write_lk);
	if (program->dead_init)
		pthread_mutex_destroy(&program->dead_lk);
	if (program->meal_init)
		pthread_mutex_destroy(&program->meal_lk);
}

void	cleanup_program(t_program *program)
{
	destroy_mutexes(program);
	if (program->philos)
		free(program->philos);
}
