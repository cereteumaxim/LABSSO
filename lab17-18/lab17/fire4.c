/* fire4.c - Part 2: the same race as fire.c, with four threads instead of two.
 * Build: gcc -Wall -Wextra -pthread -o fire4 fire4.c     Run: ./fire4
 */
#include <stdio.h>
#include <pthread.h>

#define N        1000000
#define NTHREADS 4

long counter = 0;               /* shared by all four threads */

void *work(void *arg)
{
    long id = (long)arg;

    printf("thread %ld sees counter = %ld\n", id, counter);
    for (int i = 0; i < N; i++)
        counter++;              /* still NOT atomic */
    return NULL;
}

int main(void)
{
    pthread_t t[NTHREADS];

    for (long i = 0; i < NTHREADS; i++)
        pthread_create(&t[i], NULL, work, (void *)(i + 1));
    for (int i = 0; i < NTHREADS; i++)
        pthread_join(t[i], NULL);

    long expected = (long)NTHREADS * N;
    printf("expected: %ld\n", expected);
    printf("counter:  %ld (lost: %ld, %.1f%%)\n", counter, expected - counter,
           100.0 * (expected - counter) / expected);
    return 0;
}
