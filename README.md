# Santa

サンタが落とすプレゼントに隠されたメッセージを、配達順に読み取って！

- `santa.sh`見てもわかると思う。`santa-hard.c`も割と簡単かも。
- `santa-hard`はバイナリもrevできるぜ！って心意気のあるオタクのためにあるよ！（arm64）
- `santa-hard-x86_64`はx86_64向けだね

答えがわかったら @supurazako に教えてね！

横44列・縦21行以上の端末を使っていただけるとありがたい。（それ以下は動作確認していない）

Windows では、Linux x86_64 版を WSL 2（Ubuntu など）で実行することを推奨している！

```sh
chmod +x santa-hard-linux-x86_64
./santa-hard-linux-x86_64
```

WSL で `Permission denied` と表示される場合は、Linux 側にコピーして実行するとよいかも

```sh
cp santa-hard-linux-x86_64 ~/
chmod +x ~/santa-hard-linux-x86_64
~/santa-hard-linux-x86_64
```

アニメーションは繰り返し再生されます。終了は `Ctrl+C` だよ〜
