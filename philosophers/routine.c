#include "philo.h"

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	pthread_mutex_lock(&philo->program->meal_lk);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->program->meal_lk);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!is_simulation_stopped(philo))
	{
		philo_eat(philo);
		if (is_simulation_stopped(philo))
			break;
		philo_sleep(philo);
		if (is_simulation_stopped(philo))
			break;
		philo_think(philo);
	}
	return (NULL);
}

void	*monitor_routine(void *arg)
{
	t_program	*program;

	program = (t_program *)arg;
	while (1)
	{
		if (check_death(program))
			break;
		if (check_meals_complete(program))
			break;
		usleep(100);
	}
	return (NULL);
}
