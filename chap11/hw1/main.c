#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

typedef void (*sighandler_t)(int);

/* sigaction()을 이용한 사용자 정의 signal() 구현 */
sighandler_t my_signal(int signo, sighandler_t handler)
{
    struct sigaction act, oldact;

    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oldact) < 0) {
        return SIG_ERR;
    }
    return oldact.sa_handler;
}

void alarm_handler(int signo)
{
    (void)signo;
    printf("Wake up\n");
    fflush(stdout);
    exit(0);
}

int main(void)
{
    int sec = 1;

    if (my_signal(SIGALRM, alarm_handler) == SIG_ERR) {
        perror("my_signal");
        exit(1);
    }

    alarm(5);

    while (1) {
        sleep(1);
        printf("%d second\n", sec++);
        fflush(stdout);
    }

    return 0;
}
