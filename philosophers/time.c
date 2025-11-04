#include "philo.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	precise_sleep(long milliseconds)
{
	long	start;
	long	current;
	long	remaining;

	start = get_time();
	while (1)
	{
		current = get_time();
		remaining = milliseconds - (current - start);
		if (remaining <= 0)
			break;
		if (remaining > 1)
			usleep(500);
		else
			usleep(100);
	}
}
