# Santa Hard — Writeup

対象は配布版 `santa-hard-linux-x86_64`。アドレスはビルドによって変わる。
シェル版の解説は [Santa Easy — Writeup](WRITEUP-EASY.md) を参照。

## 起動

端末を横44列・縦21行以上にする。Linux x86_64 では次のように起動する。

```sh
chmod +x santa-hard-linux-x86_64
./santa-hard-linux-x86_64
```

Windows x64 では [起動ガイド](README.md) のとおり、WSL 2 で上記の Linux 版を実行する。

終了は `Ctrl+C`。端末サイズを取得するため、標準出力を直接ファイルにリダイレクトすると起動できない。

## 1. `objdump` で箱の描画処理を探す

`strings` では完成したメッセージは見つからない。代わりに、画面に何度も出る箱のふた `+---+` を目印にする。Linux / WSL で GNU binutils の `objdump` を使う。

```sh
bin=./santa-hard-linux-x86_64
objdump -s -j .rodata "$bin" | grep -F '+---+'
```

```text
 10002d0 2e002b2d 2d2d2b00 2a20202a 20202a20  ..+---+.*  *  *
```

`+` は `2b`。行頭から2バイト先の `0x10002d2` がふたの先頭なので、このアドレスを使う命令を探す。

```sh
objdump -d -M intel --no-show-raw-insn "$bin" | grep -B 40 '10002d2'
```

`0x10026b3` と `0x100278d` に参照がある。最初の参照の少し前で、箱の中央に入れる文字を計算している。

```asm
1002637: mov DWORD PTR [rbp-0x40],0x203f207c
100263e: mov WORD PTR [rbp-0x3c],0x7c
...
100267f: mov BYTE PTR [rbp-0x3e],dl
```

x86_64 はリトルエンディアンなので、最初の2命令が書くバイト列は `7c 20 3f 20 7c 00`、つまり `| ? |` と終端のゼロ。`[rbp-0x3e]` は先頭から2バイト先の `?` なので、**`dl` が求める1文字**だ。

## 2. `dl` の計算を逆にたどる

```sh
objdump -d -M intel --no-show-raw-insn "$bin" \
  --start-address=0x1002630 --stop-address=0x1002682
```

| 命令の位置          | 計算内容                                                            |
| ------------------- | ------------------------------------------------------------------- |
| `1002644`–`100264d` | 箱番号 `i`（0始まり）を8倍し、元の値を引いて4を足す。`n = 7*i + 4`  |
| `1002650`–`100265c` | `q = (n * 0x88888889) >> 35`。この範囲では `n // 15` と同じ         |
| `1002660`–`1002666` | `q` を5倍、さらに3倍して `n` から引く。残るのは `n % 15`            |
| `1002668`           | `0x10003e8` を先頭とする表から、その位置の1バイトを読む             |
| `100266f`–`100267a` | `[rbp-0x2c]` の鍵を8ビット右シフトし、元の鍵、表の値と順に XOR する |

`dl` に残るのは下位8ビットだけ。したがって鍵の上位・下位各1バイトと表の値を XOR すればよい。

```sh
objdump -s -j .rodata "$bin" | grep -E '^[[:space:]]*10003[ef]0 '
objdump -d -M intel --no-show-raw-insn "$bin" | grep -Ei -B 1 'rbp *- *0x2c\]'
```

表は `0x10003e0` の行の後半8バイトと、次の行の先頭7バイト。途中の `00` もデータに含める。
鍵の格納先をたどると、`0x10023b0` の `mov ax,0xace1` と直後の書き込みから初期値が分かる。
最初の箱は `i = 0` なので、表の添字4の `0x00` を使う。

```text
0x00 XOR 0xac XOR 0xe1 = 0x4d = 'M'
```

## 3. 鍵の更新を再現する

```sh
objdump -d -M intel --no-show-raw-insn "$bin" \
  --start-address=0x10027c5 --stop-address=0x10027e3
```

`rol ax,0x5` は16ビットの鍵を左に5ビット回転する命令。
`lea eax,[rax+rcx-0x61c9]` で復号した文字を足し、`0x61c9` を引く。
下位16ビットでは `-0x61c9` と `+0x9e37` は同じ値になる。

`cmp r13d,0x8` と `cmovne eax,edx` により、落下フレームが8以外なら元の鍵に戻る。
つまり更新は箱ごとに1回。横断のたびに鍵をリセットせず、15箱分を続けて計算する。

```python
data = bytes.fromhex("5b 39 69 44 00 1d 1b 6c 2b 6e 02 e6 ab 76 d6")
key = 0xace1
answer = bytearray()
for i in range(len(data)):
    pos = (7 * i + 4) % len(data)
    ch = data[pos] ^ (key & 0xff) ^ (key >> 8)
    answer.append(ch)
    key = (((key << 5) | (key >> 11)) + ch + 0x9e37) & 0xffff
print(answer.decode("ascii"))
```

## 別解：目視

1箱につき約0.72秒間、同じ文字が表示される。中央に `*  *  *  *` が出たら次の周の始まり。
1横断につき3文字ずつ、5回分を書き取る。連続する `r` は別々の箱なので両方数える。

## Flag

`Merry_chr1stm4s`

メリークリスマス！
