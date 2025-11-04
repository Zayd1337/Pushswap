#include "philo.h"

int	init_mutexes(t_program *program)
{
	int	i;

	program->forks = malloc(sizeof(pthread_mutex_t) * program->philo_count);
	if (!program->forks)
		return (0);
	program->forks_init = 0;
	program->write_init = 0;
	program->dead_init = 0;
	program->meal_init = 0;
	i = 0;
	while (i < program->philo_count)
	{
		if (pthread_mutex_init(&program->forks[i], NULL) != 0)
			return (0);
		program->forks_init = i + 1;
		i++;
	}
	if (pthread_mutex_init(&program->write_lk, NULL) != 0)
		return (0);
	program->write_init = 1;
	if (pthread_mutex_init(&program->dead_lk, NULL) != 0)
		return (0);
	program->dead_init = 1;
	if (pthread_mutex_init(&program->meal_lk, NULL) != 0)
		return (0);
	program->meal_init = 1;
	return (1);
}

int	init_philosophers(t_program *program)
{
	int	i;

	program->philos = malloc(sizeof(t_philo) * program->philo_count);
	if (!program->philos)
		return (0);
	i = 0;
	while (i < program->philo_count)
	{
		program->philos[i].id = i + 1;
		program->philos[i].meals_eaten = 0;
		program->philos[i].last_meal = 0;
		program->philos[i].eating = 0;
		program->philos[i].frk_1 = &program->forks[i];
		program->philos[i].frk_2 = &program->forks[(i + 1) % program->philo_count];
		program->philos[i].program = program;
		i++;
	}
	return (1);
}

int	init_program(t_program *program)
{
	if (!init_mutexes(program))
	{
		printf("Error: Failed to initialize mutexes\n");
		return (0);
	}
	if (!init_philosophers(program))
	{
		printf("Error: Failed to initialize philosophers\n");
		return (0);
	}
	return (1);
}
