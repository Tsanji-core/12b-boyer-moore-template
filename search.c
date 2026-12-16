#include "search.h"

/* TODO 1: bad-character дүрмийн right хүснэгтийг байгуул.
 * Байхгүй байт бүрт -1; байвал хамгийн сүүлийн индексийг хадгална.
 * Зорилт: O(256+m) хугацаа.
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    for (size_t c = 0; c < 256; ++c)
        right[c] = -1;
    /* Зүүнээс баруун тийш тул сүүлийн байрлал нь үлдэнэ. */
    for (size_t j = 0; j < m; ++j)
        right[pattern[j]] = (ptrdiff_t)j;
}

/* TODO 2: Boyer-Moore-ийн bad-character хувилбарыг хэрэгжүүл.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - Pattern-ийг баруунаас зүүн тийш харьцуулна.
 * - Үл таарсан тэмдэгт болон right хүснэгтээр шилжилтээ тооцно.
 * - Алхам үргэлж эерэг байна; size_t-ийн хасалт/нэмэлтийн хязгаарыг
 *   шалгана. m>n үед n-m гэж тооцохоос өмнө буцна.
 * - Бүтэн match бүрт emit(start, context) дуудна. Давхцсан олдцыг
 *   хадгалахын тулд бүтэн match-ийн дараа нэг байрлалаар шилжинэ.
 *
 * Энэ лабораторид good-suffix дүрэм шаардахгүй.
 * Бэлтгэл O(256+m), хайлтын хамгийн муу хугацаа O(n*m).
 * Нэмэлт санах ой O(256). Emit-ийн өөрийн ажлыг хугацаанд оруулаагүй.
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    if (m == 0 || m > PTRDIFF_MAX || pattern == NULL || emit == NULL ||
        (n > 0 && text == NULL))
        return SEARCH_BAD_ARGUMENT;
    if (m > n)
        return SEARCH_OK;

    ptrdiff_t right[256];
    bm_build_rightmost(pattern, m, right);

    size_t i = 0; /* хэвийн текст дээрх эхлэл */
    while (i <= n - m) {
        size_t j = m; /* баруун талын m-j байт таарсан */
        while (j > 0 && pattern[j - 1] == text[i + j - 1])
            --j;

        size_t shift = 1;
        if (j == 0) {
            if (emit(i, context) != 0)
                return SEARCH_OUTPUT_ERROR;
        } else {
            ptrdiff_t skip = (ptrdiff_t)(j - 1) - right[text[i + j - 1]];
            if (skip > 1)
                shift = (size_t)skip;
        }
        i += shift;
    }
    return SEARCH_OK;
}
