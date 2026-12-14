# Santa Easy — Writeup

対象は `santa.sh`。バイナリ版の解説は [Santa Hard — Writeup](WRITEUP.md) を参照。

## 1. 箱に入る文字を探す

```sh
bash santa.sh
```

横44列・縦21行以上の端末で実行する。サンタが落とす箱は着地すると消える。
`Ctrl+C` で終了し、箱の中央に表示する文字がどこから来るのかを調べる。

```sh
grep -nE 'parcels|gift|label|code=' santa.sh
```

`gift` の呼び出しを見ると、第3引数は `${parcels[base+slot]}`。
`base` は横断ごとに `0, 3, 6, 9, 12` と進み、`slot` は各横断で `0, 1, 2` と変わる。
したがって配列を先頭から順に読めばよい。

## 2. `printf` を読み解く

`gift` は第3引数を `code` に入れ、次の行で表示用の文字 `label` に変換している。

```bash
printf -v label '%b' "\\$(printf '%03o' "$((code ^ 42))")"
```

最初の値 `103` で追ってみる。

1. Bash の算術式で `^` は XOR。`103 ^ 42` は10進数の `77`。
2. 内側の `printf '%03o'` は `77` を8進数の `115` に変換する。
3. 外側の `printf '%b'` は `\115` を文字 `M` として解釈する。`-v label` は結果の保存先を指定する。

つまり、各数値を `42` と XOR して文字に変換すればよい。

## 3. Bash で一括復号する

`santa.sh` から配列の行だけをコピーし、Bash で次を実行する。

```bash
parcels=(103 79 88 88 83 117 73 66 88 27 89 94 71 30 89)
for code in "${parcels[@]}"; do
    printf '%b' "\\$(printf '%03o' "$((code ^ 42))")"
done
printf '\n'
```

3番目と4番目はどちらも `88`。同じ `r` が続くが、別々の箱なので両方残す。

## Flag

`Merry_chr1stm4s`

メリークリスマス！
