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
    """CSV 形式へエクスポートするクラス

    .xlsx を .csv へ変換します。

    Attributes:
        xlsx_name (str) Excel ファイルの名前 (拡張子を除く)
        worksheets (dict[str, pd.DataFrame]) エクスポート元の Excel ファイル

    """

    def __init__(self, xlsx_path: Path) -> None:
        """コンストラクタです。

        Args:
            xlsx_path (Path) : エクスポート元の .xlsx パス

        """

        self._xlsx_name: str                     = xlsx_path.stem 
        self.worksheets: dict[str, pd.DataFrame] = {}

        try:
            self.worksheets = pd.read_excel(xlsx_path, sheet_name=None)

        except Exception as e:
            print(f"[ERROR] Excel ファイルのロードに失敗しました。\n >> {e}")

    def export(self, sheet_name: str, dst_dir: Path) -> tuple[bool, Path | None]:
        """シートを CSV ファイルへエクスポートします。

        Args:
            sheet_name (str) : エクスポートするシート名
            dst_dir (Path)   : エクスポート先のディレクトリ (絶対パス or カレントディレクトリからの相対パス)

        Returns:
            tuple[bool, Path | None]:   CSV ファイルのエクスポートに成功した場合は True , それ以外の場合は False
                                        エクスポートした CSV ファイルのフルパス

        """

        if not dst_dir.is_dir():
            print(f"[ERROR] エクスポート先がディレクトリではないようです。[{dst_dir}]")
            return False, None

        if not self.worksheets:
            print(f"[ERROR] Excel ファイルがロードできていません。[{self._xlsx_name}]")
            return False, None

        worksheet: pd.DataFrame | None = self.worksheets.get(sheet_name) # CSV として出力するシート
        if worksheet is None:
            print(f"[ERROR] エクスポートする Excel ファイルのシートが存在しません。[{sheet_name}]")
            return False, None

        dst_path: Path = dst_dir / f"[{sheet_name}]{self._xlsx_name}.csv" # エクスポート先のパス
        try:
            worksheet.to_csv(dst_path, mode="w", index=False)

            print(f"[INFO] CSV のエクスポートに成功しました。[{dst_path}]")
            return True, dst_path

        except Exception as e:
            print(f"[ERROR] CSV のエクスポートに失敗しました。[{sheet_name} {dst_path}]\n >> {e}")
            return False, None