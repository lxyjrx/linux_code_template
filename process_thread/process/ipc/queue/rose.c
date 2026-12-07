#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/stat.h>

#include <sys/msg.h>


#define MSGSIZE	128	//消息的正文大小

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
	ssize_t actual_read_bytes;
	struct msqid_ds ds;
	struct msginfo info;
	int i;

	//创建消息队列
	msgid = msgget(ftok(".", 0x2), IPC_CREAT | 0666);
	if (-1 == msgid)
	{
		perror("creat msgqueue failed");
		exit(1);
	}

	//获取单个消息队列正文总容量上限
	msgctl(msgid, IPC_STAT, &ds);
	printf("msg_qbytes: %d bytes\n", (int)ds.msg_qbytes);

	//获取单个消息正文最大长度、单个消息队列正文总容量上限、系统最大消息队列数
	msgctl(msgid, IPC_INFO, (struct msqid_ds *)&info);
	printf("msgmax: %d bytes, msgmnb: %d bytes, msgmni: %d\n", \
		info.msgmax, info.msgmnb, info.msgmni);

	while(1)
	{
		getchar();
		i = 0;
		memset(&msg, 0x0, sizeof(msg));

		//接收消息
		actual_read_bytes = msgrcv(msgid, (void *)&msg, (size_t)MSGSIZE, (long)JACKTOROSE, 0);
		printf("actual read %d bytes\n", (int)actual_read_bytes);
		
		//去掉换行符
		while(msg.mtext[i++] != '\n');
		msg.mtext[i-1] = '\0';
		printf("from jack: %s\n", msg.mtext);

		//获取当前队列的消息个数
		msgctl(msgid, IPC_STAT, &ds);
		printf("number of messages need to receive:%d\n", (int)ds.msg_qnum);

		//读到quit就退出
		if(!strncmp("quit", msg.mtext, strlen("quit")))
			break;
	}
	
	//删除消息队列
	msgctl(msgid, IPC_RMID, NULL);

	return 0;
}