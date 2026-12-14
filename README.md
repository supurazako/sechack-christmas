# Santa Hard

サンタが落とすプレゼントに隠されたメッセージを、配達順に読み取ってください。
答えは `flag{}` で囲まず、そのまま提出してください。

## Linux / Windows（WSL）

x86_64 用の Linux バイナリです。ZIP を展開し、横44列・縦21行以上の端末を使ってください。

Windows では、Linux x86_64 版を WSL 2（Ubuntu など）で実行することを推奨します。
エクスプローラーで展開先を開き、
アドレスバーに `wsl` と入力して Enter を押すと、そのフォルダで Linux シェルが開きます。
WSL が未導入なら、管理者の PowerShell で `wsl --install` を実行し、再起動後に Ubuntu の初期設定を済ませてください。

Linux または WSL のシェルで、展開先から実行します。

```sh
chmod +x santa-hard-linux-x86_64
./santa-hard-linux-x86_64
```

WSL で `Permission denied` と表示される場合は、Linux 側にコピーして実行してください。

```sh
cp santa-hard-linux-x86_64 ~/
chmod +x ~/santa-hard-linux-x86_64
~/santa-hard-linux-x86_64
```

アニメーションは繰り返し再生されます。終了は `Ctrl+C` です。
