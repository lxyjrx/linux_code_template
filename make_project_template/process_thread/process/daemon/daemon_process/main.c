#include <syslog.h>
#include <unistd.h>

#include "daemon.h"

int main(int argc, const char **argv)
{
	//创建一个精灵进程
	daemon_init();

	while(1)
	{
		syslog(LOG_DAEMON, "I am a daemon =======");
		sleep(10);
	}
	
	return 0;
}

