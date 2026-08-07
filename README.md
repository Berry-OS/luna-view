# Luna View

`luna-ui.h` を使った、gpicview風の軽量画像ビューアです。macOS風のフレームレスUI、半透明ツールバー、背景ぼかし、画像のスムーズな拡大縮小を備えています。

## スクリーンショット

<p align="center">
  <img src="docs/screenshots/luna-view-dark.webp" alt="Luna View standard dark UI" width="900">
</p>
<p align="center"><em>標準のダークUI — 画像表示、ズーム、回転、ナビゲーションを一画面に集約。</em></p>

<table>
<tr>
<td width="50%"><img src="docs/screenshots/luna-view-light-skin.webp" alt="Luna View with light screenshot skin"></td>
<td width="50%"><img src="docs/screenshots/luna-view-warm-skin.webp" alt="Luna View with warm screenshot skin"></td>
</tr>
<tr>
<td align="center"><em>Light skin</em></td>
<td align="center"><em>Warm skin</em></td>
</tr>
</table>

> スクリーンショットは実際の `luna-view.c` を描画して取得しています。Light / Warm は撮影用CSSスキンの例です。GLFW開発パッケージがない環境向けの撮影用最小互換層は `tools/screenshot/` にあります。

## 主な機能

- 画像またはフォルダーをコマンドラインから開く
- ファイルをウインドウへドラッグ＆ドロップ
- 同じフォルダー内の画像を自然順で前後移動
- ウインドウに合わせる、100%表示、ホイールズーム
- マウスドラッグによる画像移動
- 90度単位の左右回転
- フルスクリーン、スライドショー
- XDG準拠のゴミ箱移動（`gio trash`、または`trash-put`）
- 現在の画像パスをクリップボードへコピー
- PNG / JPEG / BMP / TGA / GIF先頭フレーム / HDR / PIC / PPM / PGM / PNM

## 必要ファイル

次のファイルを同じディレクトリへ置いてください。

- `luna-ui.h`（同梱）
- `stb_truetype.h`
- `stb_image.h`
- `stb_image_write.h`
- `cssparser.h`

また、GLFW 3の開発パッケージが必要です。

Debian / Ubuntu系の例:

```sh
sudo apt install build-essential pkg-config libglfw3-dev zenity libglib2.0-bin
```

## ビルド

```sh
make
```

システムへ登録する場合:

```sh
sudo make install
```

`luna-view.desktop` も `/usr/local/share/applications` にインストールされます。

## 起動

```sh
./luna-view photo.jpg
./luna-view ~/Pictures
./luna-view one.png two.jpg three.bmp
```

引数なしで起動し、「画像を開く」またはドラッグ＆ドロップも利用できます。

## ショートカット

| キー | 操作 |
|---|---|
| `←` / `→` | 前 / 次の画像 |
| `+` / `-` | 拡大 / 縮小 |
| `0` | ウインドウに合わせる |
| `1` | 100%表示 |
| `R` / `Shift+R` | 右 / 左へ回転 |
| `Space` | スライドショー |
| `F` / `F11` | フルスクリーン |
| `Delete` | ゴミ箱へ移動 |
| `Ctrl+O` | 画像を開く |
| `Ctrl+C` | 現在の画像パスをコピー |
| `Esc` | ダイアログまたはフルスクリーンを閉じる |

## 補足

- ファイル選択には `zenity`、`kdialog`、`yad` のいずれかを使用します。
- ゴミ箱移動には `gio trash` を優先し、なければ `trash-put` を使用します。直接削除は行いません。
- GLFWの制約により、Wayland環境ではフレームレスウインドウのドラッグ移動がコンポジターによって制限される場合があります。最大化・最小化・フルスクリーンは利用できます。
