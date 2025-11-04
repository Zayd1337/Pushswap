#include "philo.h"

int	create_threads(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->philo_count)
	{
		if (pthread_create(&program->philos[i].thread, NULL,
				philo_routine, &program->philos[i]) != 0)
		{
			printf("Error: Failed to create philosopher thread\n");
			return (0);
		}
		i++;
	}
	if (pthread_create(&program->monitor, NULL, monitor_routine, program) != 0)
	{
		printf("Error: Failed to create monitor thread\n");
		return (0);
	}
	return (1);
}

int	join_threads(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->philo_count)
	{
		pthread_join(program->philos[i].thread, NULL);
		i++;
	}
	pthread_join(program->monitor, NULL);
	return (1);
}
