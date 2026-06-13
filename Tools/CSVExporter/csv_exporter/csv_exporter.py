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
        worksheet (pd.DataFrame) エキスポート元の Excel ファイルのシート

    """

    def __init__(self, xlsx_path: Path, sheet_name: str) -> None:
        """コンストラクタです。

        Args:
            xlsx_path (Path) : エキスポート元の .xlsx パス
            sheet_name (str) : 読み込むシート名

        """

        self.worksheet: pd.DataFrame = None

        try:
            self.worksheet = pd.read_excel(xlsx_path, sheet_name=sheet_name)
        
        except Exception as e:
            print(f"Excel ファイルのロードに失敗しました。\n >>> {e}")

    def export(self) -> None:
        """シートを csv ファイルへエキスポートします。

        """

        if self.worksheet is None:
            print("エキスポートする Excel ファイルのシートが存在しません。")
            return
        
        print(self.worksheet)