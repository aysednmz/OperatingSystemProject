#ifndef UTILS_H
#define UTILS_H

#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>

#define MAX_THREADS 20

// Sınırlı Tampon (Bounded Buffer) Yapısı
typedef struct
{
    int *data;
    int size;
    int count;
    int in;
    int out;
    char name;

    pthread_mutex_t mutex;
    sem_t empty;
    sem_t full;
} BoundedBuffer;

// Üretici/Tüketici İş Parçacığı (Thread) Yapılandırması
typedef struct
{
    char id[10];        // Örn: "P1", "C1", "C3"
    char type;          // 'P' (Üretici) veya 'C' (Tüketici)
    char source_buffer; // Nereden okuyacak? ('A', 'B' veya yoksa '\0')
    char dest_buffer;   // Nereye yazacak? ('A', 'B' veya yoksa '\0')
    int interval;       // Çalışma hızı (ms cinsinden, örn: 2)
} ThreadConfig;

// Config dosyasından okunan genel ayarlar
typedef struct
{
    int runtime;
    int buffer_A_size;
    int buffer_B_size;

    ThreadConfig threads[MAX_THREADS]; // Sistemdeki tüm thread'lerin listesi
    int thread_count;                  // Toplam thread sayısı
} Config;

// Tampon oluşturma ve yok etme fonksiyonlarımız
void init_buffer(BoundedBuffer *buffer, int size, char name);
void free_buffer(BoundedBuffer *buffer);

#endif