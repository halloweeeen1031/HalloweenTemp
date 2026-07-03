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

from .csv_loader import ColumnSchema, CSVLoader

import pandas as pd
import struct

from pathlib     import Path
from typing      import Final
# ------------------------------------------------------------------------------
class BinaryConverter:
    """バイナリ形式へコンバートするクラス

    .csv を .bin へ変換します。

    Attributes:
        _csv_loader (CSVLoader): CSV ファイルをロードするクラス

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

        self._csv_loader: CSVLoader = CSVLoader()

    def convert(self, csv_file_path: Path, root_dir: Path) -> None:
        """CSV ファイルをバイナリファイルへコンバートします。

        Args:
            csv_file_path (Path) : バイナリへ変換する CSV ファイルのパス
            root_dir (Path)      : バイナリファイルのコンバート先のルートディレクトリ

        """

        if not root_dir.is_dir():
            print(f"[ERROR] バイナリファイルのコンバート先が見つかりません。")
            return

        df: pd.DataFrame | None = self._csv_loader.try_load(csv_file_path=csv_file_path)
        if df is None:
            return

        binary_file_path: Path = root_dir / f"Binary\{csv_file_path.stem}.bin" # コンバートするバイナリファイルのパス
        try:
            with open(binary_file_path, "wb") as f:

                tuples: list[tuple] = self._csv_loader.get_tuples(csv_file_path=csv_file_path)
                if len(tuples) < 1:
                    raise ValueError(f"実データがありません。")

                # バイナリの先頭に実データ数を追加
                f.write(struct.pack("<I", len(tuples)))
                
                column_schemata: list[ColumnSchema] = self._csv_loader.get_schemata(csv_file_path=csv_file_path)
                rows: list[dict[str, str]]          = [row._asdict() for row in tuples]
                for row in rows:
                    for data_type, data_name in column_schemata:

                        # サポートされている型かチェック
                        if data_type not in self.TYPE_INFO:
                            raise TypeError(f"サポートされていないデータ型です。[{data_type}: {data_name}]")

                        fmt, value_type = self.TYPE_INFO[data_type]
                        f.write(struct.pack(fmt, value_type(row[data_name])))

            print(f"[INFO] バイナリ変換に成功しました。[{binary_file_path}]")

        except Exception as e:
            print(f"[ERROR] バイナリ変換に失敗しました。[{binary_file_path}]\n >> {e}")

# ------------------------------------------------------------------------------
if __name__ == "__main__":

    CSV_FILE_DIR: Final[Path]  = Path(r"..\..\..\Data\Arch\CSV") # CSV ファイルが格納されているディレクトリ
    CSV_FILE_PATH: Final[Path] = CSV_FILE_DIR / "CharactorStatusMaster.csv"

    converter: BinaryConverter = BinaryConverter()

    # 存在しない CSV ファイルを元にコンバートしようとした場合
    converter.convert(csv_file_path=CSV_FILE_DIR / "Test.csv", root_dir=CSV_FILE_DIR.parent)

    print("")

    converter.convert(csv_file_path=CSV_FILE_PATH, root_dir=CSV_FILE_DIR.parent)