/*
 * 1-topshiriq, B qism, 1-variant.
 *
 * 1-masala (C asoslari): kiritilgan butun sonning raqamlari yig'indisi,
 *                        raqamlar soni va teskari sonini topish.
 * 2-masala (pointerlar): void raqamlar(int n, int *yig, int *soni)
 *                        natijalarni pointerlar orqali qaytaradi.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o main main.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define BUF_SIZE 64

/* ---------- Kiritishni tekshirish ---------- */

/*
 * Foydalanuvchidan int turidagi butun son o'qiydi.
 * Muvaffaqiyatli bo'lsa 1, aks holda 0 qaytaradi (xabar chiqariladi).
 * fgets + strtol ishlatiladi: harf, bo'sh qator, ortiqcha belgi va
 * int chegarasidan chiqish holatlari aniqlanadi.
 */
int oqi_int(const char *taklif, int *natija)
{
    char buf[BUF_SIZE];
    char *oxiri;
    long qiymat;

    printf("%s", taklif);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        printf("Xato: hech narsa kiritilmadi.\n");
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';          /* oxiridagi '\n' ni olib tashlash */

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
    while (*oxiri == ' ' || *oxiri == '\t')   /* oxiridagi bo'shliqlarga ruxsat */
        oxiri++;
    if (*oxiri != '\0') {
        printf("Xato: \"%s\" butun son emas (ortiqcha belgilar bor).\n", buf);
        return 0;
    }
    if (errno == ERANGE || qiymat < INT_MIN || qiymat > INT_MAX) {
        printf("Xato: son int chegarasidan (%d ... %d) chiqib ketdi.\n",
               INT_MIN, INT_MAX);
        return 0;
    }

    *natija = (int)qiymat;
    return 1;
}

/* ---------- 1-masala: C asoslari ---------- */

/* Sonning modulini long long ko'rinishida qaytaradi (INT_MIN uchun ham xavfsiz). */
long long modul(int n)
{
    long long m = n;
    return (m < 0) ? -m : m;
}

/* Raqamlar yig'indisi (ishorasiz, modul bo'yicha). */
int raqamlar_yigindisi(int n)
{
    long long m = modul(n);
    int yig = 0;

    while (m > 0) {
        yig += (int)(m % 10);
        m /= 10;
    }
    return yig;
}

/* Raqamlar soni; 0 sonining bitta raqami bor. */
int raqamlar_soni(int n)
{
    long long m = modul(n);
    int soni = 0;

    if (m == 0)
        return 1;
    while (m > 0) {
        soni++;
        m /= 10;
    }
    return soni;
}

/* Teskari son. Natija int ga sig'maydi (masalan 1999999999 -> 9999999991),
 * shuning uchun long long ishlatiladi. Ishora saqlanadi. */
long long teskari_son(int n)
{
    long long m = modul(n);
    long long teskari = 0;

    while (m > 0) {
        teskari = teskari * 10 + m % 10;
        m /= 10;
    }
    return (n < 0) ? -teskari : teskari;
}

/* ---------- 2-masala: pointerlar ---------- */

/* Natijalar chaqiruvchining o'zgaruvchilariga pointerlar orqali yoziladi. */
void raqamlar(int n, int *yig, int *soni)
{
    long long m = modul(n);

    *yig = 0;
    *soni = 0;

    if (m == 0) {            /* 0 soni: yig'indi 0, raqamlar soni 1 */
        *soni = 1;
        return;
    }
    while (m > 0) {
        *yig += (int)(m % 10);
        (*soni)++;
        m /= 10;
    }
}

int main(void)
{
    int n;

    printf("=== 1-variant: raqamlar yig'indisi, soni va teskari son ===\n");
    if (!oqi_int("Butun son kiriting: ", &n))
        return 1;

    /* 1-masala */
    printf("\n--- 1-masala (oddiy funksiyalar) ---\n");
    printf("Raqamlar yig'indisi : %d\n", raqamlar_yigindisi(n));
    printf("Raqamlar soni       : %d\n", raqamlar_soni(n));
    printf("Teskari son         : %lld\n", teskari_son(n));

    /* 2-masala */
    int yig, soni;
    raqamlar(n, &yig, &soni);

    printf("\n--- 2-masala (pointerlar orqali) ---\n");
    printf("Raqamlar yig'indisi : %d\n", yig);
    printf("Raqamlar soni       : %d\n", soni);
    printf("&n    = %p (n = %d)\n", (void *)&n, n);
    printf("&yig  = %p (yig = %d)\n", (void *)&yig, yig);
    printf("&soni = %p (soni = %d)\n", (void *)&soni, soni);

    return 0;
}
