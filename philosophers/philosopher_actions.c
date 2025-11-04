#include "philo.h"

void	print_status(t_philo *philo, char *status)
{
	long	timestamp;

	pthread_mutex_lock(&philo->program->write_lk);
	pthread_mutex_lock(&philo->program->dead_lk);
	if (philo->program->dead_flag == 0)
	{
		timestamp = get_time() - philo->program->start_time;
		printf("%ld %d %s\n", timestamp, philo->id, status);
	}
	pthread_mutex_unlock(&philo->program->dead_lk);
	pthread_mutex_unlock(&philo->program->write_lk);
}

int	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->frk_1);
	print_status(philo, "has taken a fork");
	if (philo->program->philo_count == 1)
	{
		precise_sleep(philo->program->time_to_die);
		pthread_mutex_unlock(philo->frk_1);
		return (0);
	}
	pthread_mutex_lock(philo->frk_2);
	print_status(philo, "has taken a fork");
	return (1);
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->frk_2);
	pthread_mutex_unlock(philo->frk_1);
}

void	philo_eat(t_philo *philo)
{
	if (!take_forks(philo))
		return;
	pthread_mutex_lock(&philo->program->meal_lk);
	philo->eating = 1;
	philo->last_meal = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->program->meal_lk);
	print_status(philo, "is eating");
	precise_sleep(philo->program->time_to_eat);
	pthread_mutex_lock(&philo->program->meal_lk);
	philo->eating = 0;
	pthread_mutex_unlock(&philo->program->meal_lk);
	release_forks(philo);
}

void	philo_sleep(t_philo *philo)
{
	print_status(philo, "is sleeping");
	precise_sleep(philo->program->time_to_sleep);
}

void	philo_think(t_philo *philo)
{
	print_status(philo, "is thinking");
}
