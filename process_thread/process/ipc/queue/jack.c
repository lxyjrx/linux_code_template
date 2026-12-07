#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/msg.h>

#define MSGSIZE	128

//定义消息的类型
enum msgtype
{
	JACKTOROSE = 1,
	ROSETOJACK = 2
};

struct msg_buf 
{
	long mtype;       /* message type, must be > 0 */
	char mtext[MSGSIZE];    /* message data */
};

int main(int argc, const char **argv)
{
	int msgid;
	struct msg_buf msg;

	//创建或打开消息队列
	msgid = msgget(ftok(".", 0x2), IPC_CREAT | 0666);
	if (-1 == msgid)
	{
		perror("creat msgqueue failed");
		exit(1);
	}

	while(1)
	{
		memset(&msg, 0x0, sizeof(msg));
		
		msg.mtype = JACKTOROSE;	//消息的标签
		fgets(msg.mtext, MSGSIZE, stdin);	//从键盘输入填充消息正文

		msgsnd(msgid, (const void *)&msg, strlen(msg.mtext), 0);	//发送消息到队列

		if(!strncmp("quit", msg.mtext, strlen("quit")))
			break;
	}

	return 0;
}