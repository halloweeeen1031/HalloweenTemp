"""Excel ファイルを CSV ファイルへエクスポートするためのモジュール

note: 
    ・pandasでExcelファイル（xlsx, xls）の読み込み（read_excel） | note.nkmk.me
        https://note.nkmk.me/python-pandas-read-excel/

Copyright (C) Halloween
"""

import pandas as pd

from pathlib import Path
# ------------------------------------------------------------------------------
class CSVExporter:
    """CSV 形式へエキスポートするクラス

    .xlsx を .csv へ変換します。

    Attributes:
        worksheets (dict[str, pd.DataFrame]) エキスポート元の Excel ファイル

    """

    def __init__(self, xlsx_path: Path) -> None:
        """コンストラクタです。

        Args:
            xlsx_path (Path) : エキスポート元の .xlsx パス

        """

        self.worksheets: dict[str, pd.DataFrame] = None

        try:
            self.worksheets = pd.read_excel(xlsx_path, sheet_name=None)
        
        except Exception as e:
            print(f"Excel ファイルのロードに失敗しました。\n >> {e}")

    def export(self, sheet_name: str) -> None:
        """シートを csv ファイルへエキスポートします。

        Args:
            sheet_name (str) : エキスポートするシート名

        Returns:


        """

        try:
            worksheet: pd.DataFrame = self.worksheets[sheet_name]
            print(worksheet)

        except Exception as e:
            print(f"エキスポートする Excel ファイルのシートが存在しません。\n >> {e}")
            return None