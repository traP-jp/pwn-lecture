# Pwn 講習会

## 含まれるもの

| ツール | 用途 |
| --- | --- |
| **Pwndbg** | GDB 拡張 |
| **Pwntools** | exploit 作成用 Python ライブラリ |
| **gdb / gdb-multiarch** | デバッガ本体 |
| **ROPgadget** | ROP ガジェット探索 |
| **one_gadget** | libc の execve ワンショットガジェット探索 |
| **checksec** | バイナリの保護機構（NX/PIE/Canary 等）確認 |
| gcc-multilib / libc6-dbg | 32bit バイナリのビルド・実行 |
| ltrace / strace / patchelf / xxd | 解析ユーティリティ |

## よく使う gdb コマンド

### 実行制御

| コマンド | 用途 |
| --- | --- |
| `run` (`r`) | プログラムを実行 |
| `run < input.txt` | ファイルを標準入力として実行（cyclic パターンの流し込みなど） |
| `start` | `main` にブレークして実行開始 |
| `continue` (`c`) | 実行を再開 |
| `next` (`n`) / `step` (`s`) | 1行ずつステップ実行 |
| `nexti` (`ni`) / `stepi` (`si`) | 命令単位でステップ実行 |
| `finish` | 現在の関数の return まで実行 |

### ブレークポイント

| コマンド | 用途 |
| --- | --- |
| `break <addr/func>` (`b`) | ブレークポイントを設置（例: `b *main+50`） |
| `delete <n>` | ブレークポイント削除 |
| `info breakpoints` | ブレークポイント一覧 |

### 情報表示・状態確認 (pwndbg 拡張)

| コマンド | 用途 |
| --- | --- |
| `context` (`ctx`) | レジスタ・逆アセンブル・スタックをまとめて表示 |
| `stack <n>` | スタックを n 行表示（オーバーフローで書き換わった範囲の確認） |
| `telescope <addr> <n>` | 指定アドレスから n 行分メモリを逆参照して表示（リターンアドレス周辺の確認に便利） |
| `disassemble` (`disas`) | 関数を逆アセンブル（バッファのオフセットや呼び出し規約の確認） |
| `vmmap` | メモリマップを表示（NX/PIE のベースアドレスや権限確認） |
| `checksec` | 保護機構（NX/PIE/Canary/RELRO）を確認。ROP が必要かどうかの判断に使う |
| `canary` | スタックカナリアの値を表示 |

### オフセット特定・メモリ確認

| コマンド | 用途 |
| --- | --- |
| `cyclic <n>` | de Bruijn パターンを n バイト生成し、入力に使ってオーバーフロー位置を探る |
| `cyclic -l <value>` | クラッシュ時の値からリターンアドレスまでのオフセットを特定 |
| `x/<n><f><u> <addr>` | メモリをダンプ（例: `x/20xg $rsp` でスタックを直接確認） |
| `p <expr>` / `print <expr>` | レジスタや変数の値を表示（例: `p $rip`） |
| `set $rip = <val>` | `rip` レジスタの値を書き換え |

### ROP / ガジェット探索

| コマンド | 用途 |
| --- | --- |
| `rop --grep <pattern>` | pwndbg 内でバイナリ・libc からガジェットを検索（例: `pop rdi; ret` を探す） |
| `got` | GOT テーブルを表示（GOT overwrite やリークの足がかりに） |

> コマンド一覧は GDB 内で `help` / pwndbg の場合は各コマンドに `--help` を付けると詳細を確認できます。



## 使い方

### GitHub Codespaces
1. リポジトリの **Code → Codespaces → Create codespace** で起動。
2. 初回はコンテナのビルドに数分かかります。


### ローカル (VS Code Dev Containers 拡張)
1. Docker Desktop を起動。
2. VS Code でこのフォルダを開き、**Reopen in Container** を選択。

> Apple Silicon でもエミュレートしてくれるので一応動かせるらしいです。

