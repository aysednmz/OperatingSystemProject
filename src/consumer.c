#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../common/utils.h"

// Global tamponlarımıza erişim sağlıyoruz
extern BoundedBuffer buffer_A;
extern BoundedBuffer buffer_B;

// Tüketici (Consumer) iş parçacığının yapacağı görev
void *consumer_routine(void *arg)
{
    ThreadConfig *config = (ThreadConfig *)arg;

    // Nereden okuyacak? (Kaynak)
    BoundedBuffer *src = (config->source_buffer == 'A') ? &buffer_A : &buffer_B;

    // Nereye yazacak? (Hedef var mı? Örn: B>C3>A durumu)
    BoundedBuffer *dest = NULL;
    if (config->dest_buffer == 'A')
        dest = &buffer_A;
    else if (config->dest_buffer == 'B')
        dest = &buffer_B;

    while (1)
    {
        // 1. Kaynak tampondan veri almak için bekle (Tamponda DOLU yer var mı?)
        sem_wait(&src->full);

        // 2. Kritik bölgeye girmek için Mutex kilidini al
        pthread_mutex_lock(&src->mutex);
        printf("Thread %s has Lock %c...\n", config->id, src->name);

        // 3. Veriyi oku ve tampondan çıkar
        int item = src->data[src->out];
        src->out = (src->out + 1) % src->size;
        src->count--;

        // İşlem logu
        printf("<-- Thread %s tuketti: %d <- Tampon %c\n", config->id, item, src->name);

        // 4. Kritik bölgeden çık, Mutex kilidini bırak
        printf("Thread %s released Lock %c\n", config->id, src->name);
        pthread_mutex_unlock(&src->mutex);

        // 5. Tampondaki BOŞ yer sayısını 1 artır (Üreticilere haber ver)
        sem_post(&src->empty);

        // 6. Tüketim/Hesaplama süresi kadar bekle (ms -> mikrosaniye)
        usleep(config->interval * 1000);

        // 7. EKSTRA: Eğer bu tüketici başka bir tampona veri üretiyorsa (Örn: B>C3>A)
        if (dest != NULL)
        {
            sem_wait(&dest->empty); // Hedefte boş yer bekle

            pthread_mutex_lock(&dest->mutex); // Hedefi kilitle
            printf("Thread %s has Lock %c (Yonlendirme)...\n", config->id, dest->name);

            // Veriyi hedefe ekle
            dest->data[dest->in] = item;
            dest->in = (dest->in + 1) % dest->size;
            dest->count++;

            printf("--> Thread %s yonlendirdi: %d -> Tampon %c\n", config->id, item, dest->name);

            printf("Thread %s released Lock %c\n", config->id, dest->name);
            pthread_mutex_unlock(&dest->mutex); // Hedefin kilidini bırak

            sem_post(&dest->full); // Hedefin dolu sayısını artır
        }
    }

    return NULL;
}