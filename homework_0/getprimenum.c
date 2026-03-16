/*
 * Get prime numbers up to N using trial division
 *
 * Compile:
 *   gcc -Wall -Wextra -g -o get getprimenum.c -lm
 *
 * Note: sqrt() is in libm; always add -lm when linking.
 *
 * Functions:
 *   is_prime(n)          - return 1 if n is prime, 0 otherwise
 *   print_primes(limit)  - print all primes up to limit
 *   count_primes(limit)  - return the count of primes up to limit
 */

#include <stdio.h>
#include <math.h>

/*
 * Check whether n is a prime number.
 * Uses trial division up to sqrt(n) for efficiency.
 * Returns 1 if prime, 0 otherwise.
 */
int is_prime(int n) {
    if (n < 2)
        return 0;
    if (n == 2)
        return 1;
    if (n % 2 == 0)
        return 0;
    int limit = (int)sqrt((double)n);
    for (int i = 3; i <= limit; i += 2) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

/* Return the count of primes in the range [2, limit] */
int count_primes(int limit) {
    int count = 0;
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i))
            count++;
    }
    return count;
}

/* Print all prime numbers in the range [2, limit] */
void print_primes(int limit) {
    printf("Primes up to %d:\n", limit);
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i))
            printf("%d ", i);
    }
    printf("\nTotal: %d primes\n", count_primes(limit));
}

int main(void) {
    int limit = 100;

    print_primes(limit);

    printf("\nis_prime tests:\n");
    int tests[] = {0, 1, 2, 3, 4, 17, 18, 97, 100};
    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++)
        printf("  is_prime(%3d) = %d\n", tests[i], is_prime(tests[i]));

    return 0;
}
