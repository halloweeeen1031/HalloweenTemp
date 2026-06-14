"""CSV ファイルをバイナリファイルへ変換するためのモジュール

note: 
    ・pandasでCSV/TSVファイル読み込み（read_csv, read_table） | note.nkmk.me
        https://note.nkmk.me/python-pandas-read-csv-tsv/
    ・pandasの基本と応用：データ構造からデータ抽出・加工、統計分析まで #Python - Qiita
        https://qiita.com/Tomato_otamoT/items/0cadec5c7ebec86aed37
    ・pandasで任意の位置の値を取得・変更するat, iat, loc, iloc | note.nkmk.me
        https://note.nkmk.me/python-pandas-at-iat-loc-iloc/#google_vignette
    ・Pythonでのバイトデータ処理: struct.packとstruct.unpackの使い方 #PACK - Qiita
        https://qiita.com/yuu_7_ns/items/82fd791c7286c5cad43e
    ・Python の Final - 型ヒントで定数と変更できない属性を宣言する。 #mypy - Qiita
        https://qiita.com/domodomodomo/items/14ea2e27d2871758e931
    ・python クラスメソッドとスタティックメソッド | Old Coders Never Die
        https://dev.fullstack-cat.com/archives/667
        
Copyright (C) Halloween
"""

import pandas as pd
import struct

from pathlib import Path
from typing  import Any, Final, Iterator
# ------------------------------------------------------------------------------
class BinaryConverter:
    """バイナリ形式へコンバートするクラス

    .csv を .bin へ変換します。

    """

    # C++ データ型に紐づくフォーマット文字列と Python データ型
    TYPE_INFO: Final[dict[str, tuple[str, type]]] = {
        # note() Windows はリトルエンディアンが基本のため
        "s32": ("<i", int),
        "u64": ("<Q", int)
    }

    def __init__(self) -> None:
        """コンストラクタです。
        """

        pass

    @staticmethod
    def _try_load_csv(csv_path: Path) -> pd.DataFrame | None:
        """CSV ファイルを読み込みます。

        Args:
            csv_path (Path): 読み込む CSV ファイルのパス

        Returns:
            pd.DataFrame | None: 読み込みに成功した場合はそのデータ、失敗した場合は None
        
        """

        try:
            return pd.read_csv(csv_path)

        except Exception as e:
            print(f"[ERROR] CSV の読み込みに失敗しました。[{csv_path}]\n >> {e}")
            return None
        
    @staticmethod
    def _get_data_types(df: pd.DataFrame) -> tuple[str, ...]:
        """各列のデータ型を取得します。

        Args:
            df (pd.DataFrame): CSV ファイルのデータ

        Returns:
            tuple[str, ...]: 各列のデータ型
        """

        if len(df) < 1:
            raise ValueError("データ型の定義が存在しません。")

        it: Iterator = df.itertuples(index=False)
        return next(it)

    def convert(self, csv_path: Path, dst_dir: Path) -> None:
        """CSV ファイルをバイナリファイルへコンバートします。

        Args:
            csv_path (Path) : バイナリへ変換する CSV ファイルのパス
            dst_dir (Path)  : コンバート先のディレクトリ (絶対パス or カレントディレクトリからの相対パス)

        """

        if not dst_dir.is_dir():
            print(f"[ERROR] コンバート先がディレクトリではないようです。")
            return

        df: pd.DataFrame | None = self._try_load_csv(csv_path)
        if df is None:
            return

        dst_path: Path = dst_dir / f"{csv_path.stem}.bin" # バイナリのパス
        try:
            with open(dst_path, "wb") as fp:

                data_num: int = len(df) - 1 # データ数 (型情報を除く)
                if data_num < 1:
                    raise ValueError(f"データ行がありません。[{csv_path}]")

                fp.write(struct.pack("<I", data_num))
                
                data_types: tuple[Any, ...] = self._get_data_types(df)
                
                # データ型の次の行から読み込む
                for row in df.iloc[1:].itertuples(index=False):
                    for i, value in enumerate(row):
                        data_type: str = str(data_types[i]).strip().lower()

                        # サポートされている型かチェック
                        if data_type not in self.TYPE_INFO:
                            raise TypeError(f"サポートされていないデータ型です。[{df.columns[i]}: {data_type}]")

                        fmt, value_type = self.TYPE_INFO[data_type]
                        fp.write(struct.pack(fmt, value_type(value)))

            print(f"[INFO] バイナリ変換に成功しました。[{dst_path}]")

        except Exception as e:
            print(f"[ERROR] バイナリ変換に失敗しました。[{dst_path}]\n >> {e}")