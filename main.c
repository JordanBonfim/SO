
#include "resource_monitor.h"
#include <unistd.h>
int main() {
    pthread_t t_barbeiro;
    pthread_t clientes[10];

    initMonitor();

    pthread_create(&t_barbeiro, NULL, barber, NULL);

    // Cria alguns clientes em tempos diferentes
    for (int i = 0; i < 10; i++) {
        pthread_create(&clientes[i], NULL, client, NULL);
        sleep(1);
    }

    for (int i = 0; i < 10; i++)
        pthread_join(clientes[i], NULL);

    pthread_cancel(t_barbeiro);
    destroyMonitor();

    return 0;
}
