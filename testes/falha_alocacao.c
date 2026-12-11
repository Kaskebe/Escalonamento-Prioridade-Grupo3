#include <stddef.h>
#include <stdlib.h>

/* Com --wrap=malloc, o teste pode falhar uma chamada sem alterar o simulador. */
void *__real_malloc(size_t tamanho);

void *__wrap_malloc(size_t tamanho)
{
    static unsigned long chamada = 0;
    const char *numero = getenv("FALHAR_MALLOC");
    ++chamada;
    if (numero != NULL && chamada == strtoul(numero, NULL, 10)) {
        return NULL;
    }
    return __real_malloc(tamanho);
}
