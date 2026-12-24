# C-minus Yazılım Dili

C'nin basit bir subseti. C-minus'ta, C'ye ait
- `if` ve `while` keywordleri,
- Değişkenler,
- `+`, `-`, `*`, `/`, `%` (modulus) işlemleri ve
- `>=`, `>`, `<`, `<=`, `==`, `!=` karşılaştırma işlemleri bulunmakta.

Değişkenlerin hepsi `double` olarak, otomatik tanımlanıyor. Tanımlanmamış
bir değişkenin değeri 0'dır, bir yerde atama yaptığınız anda değişken
tanımlanır. Ekrana değer yazdırmak içinse özel `print` keyword'ü bulunur.

```c
x = 123;
y = 1 + 2 / 3;

if (x >= y) {
    print y * 2;
}

while (y < x) {
    y = y + 1;
}
```
