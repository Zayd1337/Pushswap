#include "philo.h"

int	is_simulation_stopped(t_philo *philo)
{
	int	stopped;

	pthread_mutex_lock(&philo->program->dead_lk);
	stopped = philo->program->dead_flag;
	pthread_mutex_unlock(&philo->program->dead_lk);
	return (stopped);
}

int	check_death(t_program *program)
{
	int		i;
	long	current_time;
	long	time_since_meal;

	i = 0;
	while (i < program->philo_count)
	{
		pthread_mutex_lock(&program->meal_lk);
		current_time = get_time();
		time_since_meal = current_time - program->philos[i].last_meal;
		if (time_since_meal > program->time_to_die && !program->philos[i].eating)
		{
			pthread_mutex_unlock(&program->meal_lk);
			pthread_mutex_lock(&program->write_lk);
			pthread_mutex_lock(&program->dead_lk);
			if (program->dead_flag == 0)
			{
				printf("%ld %d died\n", current_time - program->start_time,
					program->philos[i].id);
				program->dead_flag = 1;
			}
			pthread_mutex_unlock(&program->dead_lk);
			pthread_mutex_unlock(&program->write_lk);
			return (1);
		}
		pthread_mutex_unlock(&program->meal_lk);
		i++;
	}
	return (0);
}

int	check_meals_complete(t_program *program)
{
	int	i;
	int	all_finished;

	if (program->meals_required == -1)
		return (0);
	pthread_mutex_lock(&program->meal_lk);
	all_finished = 1;
	i = 0;
	while (i < program->philo_count)
	{
		if (program->philos[i].meals_eaten < program->meals_required)
		{
			all_finished = 0;
			break;
		}
		i++;
	}
	pthread_mutex_unlock(&program->meal_lk);
	if (all_finished)
	{
		pthread_mutex_lock(&program->dead_lk);
		program->dead_flag = 1;
		pthread_mutex_unlock(&program->dead_lk);
		return (1);
	}
	return (0);
}
