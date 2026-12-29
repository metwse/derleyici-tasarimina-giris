/**
 * @file scanner.h
 * @brief Scanner
 *
 * Metin girdisinden keyword, identifier, sayı ya da punctuation çıkarmayı
 * sağlayan yardımcı fonksiyonlar sağlar.
 *
 * <a href="https://en.wikipedia.org/wiki/Lexical_analysis#Rule-based_programs">Lexeme</a>,
 * scanner'ın girdi metnini sytax elemanlarına bölmesi sonucu oluşan string
 * gruplarıdır.
 *
 * @dotfile dot/lexical-analysis.dot
 *
 * C-minus'un scanner implementasyonu, girdi üzerinde bir sonraki lexeme'nin
 * uygun kategoride ve metinde olduğunu kontrol ederek girdi üzerinde
 * ilerlemeyi sağlar. Örneğin grafikteki girdi,
 *
 * ```c
 * const char *source = "if (x==-1)"
 *
 *                           döndüğü değer, yeni source değeri
 * consume_keyword(&source, "if"); // true, " (x==-1)"
 * consume_punct(&source, "(");    // true, "x==-1)"
 * consume_ident(&source, ...);    // true, "==-1)"
 * consume_punct(&source, "==");   // true, "-1)"
 * consume_punct(&source, "-");    // true, "1)"
 * ...
 * ```
 *
 * şeklindeki fonksion çağrılarıyla analiz edilebilir.
 *
 * Scanner, iki çeşit yardımcı fonksiyon sağlar:
 * - `consume_*`: lexeme'yi kontrol eder, source pointer'ı lexemeden bir
 *   sonraki char'a işaret edecek şekilde günceller.
 * - `peek_*`: `consume_*` ile aynı mantıkla çalışır, ama source pointer'ı
 *   lexeme'nin üzerinde bırakır.
 *
 * Yani `source = "if ..."` durumunda, `peek_keyword(&source, "if")`, source'u
 * `"if ..."` olarak bırakır.
 */

#ifndef CM_SCANNER_H
#define CM_SCANNER_H

#include <stdbool.h>
#include <stddef.h>


/** @brief Bir sonraki keyword'ü doğrular. */
bool peek_keyword(const char **source, const char *keyword);
/** @brief Bir sonraki keywordü doğrular, source'u günceller. */
bool consume_keyword(const char **source, const char *keyword);

/** @brief Bir sonraki punctuation'u doğrular. */
bool peek_punct(const char **source, const char *punct);
/** @brief Bir sonraki punctuation'u doğrular, source'u günceller. */
bool consume_punct(const char **source, const char *punct);

/** @brief Bir sonraki sayıyı okur, okunan sayıyı `out_num` pointer'ına yazar. */
bool peek_num(const char **source, double *out_num);
/** @brief Bir sonraki sayıyı okur, okunan sayıyı `out_num` pointer'ına yazar,
 * source'u günceller. */
bool consume_num(const char **source, double *out_num);

/** @brief Bir sonraki identifier'ı okur, uzunluğunu `out_len` pointer'ına
 * yazar. */
bool peek_ident(const char **source, size_t *out_len);
/** @brief Bir sonraki identifier'ı okur, uzunluğunu `out_len` pointer'ına
 * yazar, source'u günceller. */
bool consume_ident(const char **source, size_t *out_len);


#endif
