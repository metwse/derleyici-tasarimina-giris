# C-minus Yazılım Dili

C'nin basit bir subseti. C-minus'ta, C'ye ait
- `if` ve `while` keyword'leri,
- Değişkenler,
- `+`, `-`, `*`, `/`, `%` (modulus) işlemleri,
- `!` (not), `-` (negate) operatörleri ve
- `>=`, `>`, `<`, `<=`, `==`, `!=` karşılaştırma işlemleri bulunmakta.

Değişkenlerin hepsi `double` olarak, otomatik tanımlanıyor. Tanımlanmamış
bir değişkenin değeri 0'dır, bir yerde atama yaptığınız anda değişken
tanımlanır. Ekrana değer yazdırmak içinse özel `print` keyword'ü bulunur.

```c
x = 123;
y = 1 + 2 / -3;

if (x >= y) {
    print y * 2;
}

while (y < x) {
    y = y + 1;
}
```

`inspect` keyword'ü ile de bir statement'in grafiğini çizdirmek ve bytecode
karşılığını görmek mümkündür. C-minus'ı debug etmek için kullanılabilir.

```c
inspect if (x > 0) x = 1;
```

## İnteraktif C-minus Interpreter

C-minus'u `make -j` ile compile edip `target/cm` konumundaki `cm`
interpreter'ını çalıştırabilirsiniz:

```txt
metw@metw:~/derleyici-tasarimina-giris/cm$ ./target/cm
C-minus yazılım dili - Metehan Selvi <me@metehanselvi.com>
>>> x = 5;
>>> while (x > 0) { \
...     x = x - 1; \
...     print x; \
... }
4
3
2
1
0
>>>
```

C-minus'u `cm` üzerinden çalıştırdığınızda, birden fazla satırdan oluşan bir
statement için satır sonuna `\` eklemeniz gerekmektedir.
