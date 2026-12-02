/*
 * 2-topshiriq, 1-variant.
 * Dinamik massivni kiritib, uni faqat pointer arifmetikasi yordamida
 * ([] ishlatmasdan) teskari tartibga keltirish.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -g -o main main.c
 * Tekshirish   : valgrind --leak-check=full ./main
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define BUF_SIZE 64
#define MAX_N 1000000     /* massiv o'lchamining yuqori chegarasi */

/* Bitta int o'qiydi (fgets + strtol). Muvaffaqiyatli bo'lsa 1, aks holda 0. */
int oqi_int(const char *taklif, int *natija)
{
    char buf[BUF_SIZE];
    char *oxiri;
    long qiymat;

    if (taklif != NULL)
        printf("%s", taklif);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        printf("Xato: kiritish tugadi yoki o'qib bo'lmadi.\n");
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';
    if (buf[0] == '\0') {
        printf("Xato: bo'sh qiymat kiritildi.\n");
        return 0;
    }

    errno = 0;
    qiymat = strtol(buf, &oxiri, 10);
    if (oxiri == buf) {
        printf("Xato: \"%s\" butun son emas.\n", buf);
        return 0;
    }
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0') {
        printf("Xato: \"%s\" butun son emas (ortiqcha belgilar bor).\n", buf);
        return 0;
    }
    if (errno == ERANGE || qiymat < INT_MIN || qiymat > INT_MAX) {
        printf("Xato: son int chegarasidan chiqib ketdi.\n");
        return 0;
    }
    *natija = (int)qiymat;
    return 1;
}

/* n ta elementga dinamik xotira ajratadi; xato bo'lsa NULL qaytaradi. */
int *massiv_yarat(int n)
{
    int *a = (int *)malloc((size_t)n * sizeof(int));
    if (a == NULL)
        printf("Xato: xotira ajratib bo'lmadi (malloc NULL qaytardi).\n");
    return a;
}

/* n ta elementni o'qiydi; elementlarga faqat a + i orqali murojaat. */
int massiv_oqi(int *a, int n)
{
    for (int i = 0; i < n; i++) {
        printf("a[%d] = ", i);
        if (!oqi_int(NULL, a + i))
            return 0;
    }
    return 1;
}

/* Massivni chiqaradi (pointer arifmetikasi bilan). */
void massiv_chiqar(const char *sarlavha, const int *a, int n)
{
    printf("%s", sarlavha);
    for (int i = 0; i < n; i++)
        printf("%d ", *(a + i));
    printf("\n");
}

/*
 * Massivni joyida teskari tartibga keltiradi.
 * Argument pointer orqali o'zgartiriladi: chap pointer boshdan,
 * o'ng pointer oxirdan bir-biriga qarab yuradi.
 */
void teskari(int *a, int n)
{
    int *chap = a;
    int *ong = a + n - 1;

    while (chap < ong) {
        int t = *chap;
        *chap = *ong;
        *ong = t;
        chap++;
        ong--;
    }
}

int main(void)
{
    int n;
    int *a = NULL;
    int kod = 0;

    printf("=== 2-topshiriq, 1-variant: dinamik massivni teskarilash ===\n");
    if (!oqi_int("Massiv o'lchamini kiriting (1..1000000): ", &n))
        return 1;
    if (n <= 0 || n > MAX_N) {
        printf("Xato: o'lcham 1 dan %d gacha bo'lishi kerak.\n", MAX_N);
        return 1;
    }

    a = massiv_yarat(n);
    if (a == NULL)
        return 1;

    printf("Manzil (a) = %p, hajmi = %zu bayt\n", (void *)a,
           (size_t)n * sizeof(int));

    if (!massiv_oqi(a, n)) {
        kod = 1;                       /* xato bo'lsa ham xotira bo'shatiladi */
    } else {
        massiv_chiqar("Asl massiv    : ", a, n);
        teskari(a, n);
        massiv_chiqar("Teskari massiv: ", a, n);
    }

    free(a);
    a = NULL;                          /* dangling pointer oldini olish */
    return kod;
}
