"""Excel ファイルを CSV ファイルへエクスポートするためのモジュール

note: 
    ・pandasでExcelファイル（xlsx, xls）の読み込み（read_excel） | note.nkmk.me
        https://note.nkmk.me/python-pandas-read-excel/
    ・pandasでCSVファイルの書き込み・追記（to_csv） | note.nkmk.me
        https://note.nkmk.me/python-pandas-to-csv/

Copyright (C) Halloween
"""

import pandas as pd

from pathlib import Path
# ------------------------------------------------------------------------------
class CSVExporter:
    """CSV 形式へエキスポートするクラス

    .xlsx を .csv へ変換します。

    Attributes:
        xlsx_name (str) Excel ファイルの名前 (拡張子を除く)
        worksheets (dict[str, pd.DataFrame]) エキスポート元の Excel ファイル

    """

    def __init__(self, xlsx_path: Path) -> None:
        """コンストラクタです。

        Args:
            xlsx_path (Path) : エキスポート元の .xlsx パス

        """

        self.xlsx_name: str                      = xlsx_path.stem 
        self.worksheets: dict[str, pd.DataFrame] = None

        try:
            self.worksheets = pd.read_excel(xlsx_path, sheet_name=None)

        except Exception as e:
            print(f"[ERROR] Excel ファイルのロードに失敗しました。\n >> {e}")

    def export(self, sheet_name: str, dst_dir: Path) -> None:
        """シートを csv ファイルへエキスポートします。

        Args:
            sheet_name (str) : エキスポートするシート名
            dst_dir (str)    : エキスポート先のディレクトリ (絶対パス or カレントディレクトリからの相対パス)

        Returns:
            str: CSV 形式の文字列

        """

        worksheet: pd.DataFrame = None # CSV として出力するシート
        try:
            worksheet = self.worksheets[sheet_name]

        except Exception as e:
            pass

        if worksheet is None:
            print(f"[ERROR] エキスポートする Excel ファイルのシートが存在しません。")
            return None
        
        if not dst_dir.is_dir():
            print(f"[ERROR] エキスポート先がディレクトリではないようです。[{dst_dir}]")
            return None

        dst_path: Path = dst_dir / f"[{sheet_name}]{self.xlsx_name}.csv" # エキスポート先のパス

        csv: str = ""
        try:
            csv = worksheet.to_csv(dst_path, mode="w", index=False)

        except Exception as e:
            print(f"[ERROR] CSV のエキスポートに失敗しました。[{sheet_name} {dst_path}]\n >> {e}")

        print(f"[INFO] CSV のエキスポートに成功しました。[{dst_path}]")
        return csv