# gonbrainfuck

ジョーク言語（？）brainfuckのインタプリタ

## 主な機能

* brainfuckコードの実行

* Ook!のコンパイル・デコンパイル

* gonによって拡張されたgon-brainfuckコードの実行

* gon-brainfuckでのBRK、ブレークポイント

* ぬこ氏によって作成されたbraincrashの実行

## gon-brainfuckとは？？

gonが~~勝手に~~改造したbrainfuckの派生言語

BRK命令、#が追加された。また、それをインタプリタにセットし、ハンドラを指定することで、ブレークポイントを処理することができる。

ハンドラはboolを返すが、falseを返した場合は強制終了となる。

Ook!でも利用可能である。

未定義なOok? Ook?をBRKに割り当てている。