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
from typing  import Final
# ------------------------------------------------------------------------------
class CSVExporter:
    """CSV ファイルへエクスポートするクラス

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
            self.worksheets = pd.read_excel(io=xlsx_path, sheet_name=None)

        except Exception as e:
            print(f"[ERROR] Excel ファイルのロードに失敗しました。\n >> {e}")

    def export(self, sheet_name: str, root_dir: Path) -> Path | None:
        """シートを CSV ファイルへエクスポートします。

        Args:
            sheet_name (str) : エクスポートするシート名
            root_dir (Path)  : CSV ファイルのコンバート先のルートディレクトリ

        Returns:
            Path | None: エクスポートに成功した場合は CSV ファイルのフルパス、それ以外の場合は None

        """

        if not root_dir.is_dir():
            print(f"[ERROR] CSV ファイルのエクスポート先が見つかりません。[{root_dir}]")
            return None

        if not self.worksheets:
            print(f"[ERROR] Excel ファイルがロードできていません。[{self._xlsx_name}]")
            return None

        worksheet: pd.DataFrame | None = self.worksheets.get(sheet_name) # CSV として出力するシート
        if worksheet is None:
            print(f"[ERROR] エクスポートする Excel ファイルのシートが存在しません。[{sheet_name}]")
            return None

        csv_file_path: Path = root_dir / f"CSV\{self._xlsx_name}{sheet_name}.csv" # エクスポート先のパス
        try:
            worksheet.to_csv(path_or_buf=csv_file_path, mode="w", index=False)

            print(f"[INFO] CSV ファイルのエクスポートに成功しました。[{csv_file_path}]")
            return csv_file_path

        except Exception as e:
            print(f"[ERROR] CSV ファイルのエクスポートに失敗しました。[{sheet_name} {csv_file_path}]\n >> {e}")
            return None
        
# ------------------------------------------------------------------------------
if __name__ == "__main__":

    XLSX_FILE_DIR: Final[Path]  = Path(r"..\..\..\Data\Arch\Excel") # Excel ファイルが格納されているディレクトリ
    XLSX_FILE_PATH: Final[Path] = XLSX_FILE_DIR / "CharactorStatus.xlsx"

    # 存在しない Excel ファイルをロードしようとした場合
    exporter: CSVExporter = CSVExporter(xlsx_path=XLSX_FILE_DIR / "Test.xlsx")

    print("")

    # 存在しないシート名をロードしようとした場合
    exporter = CSVExporter(xlsx_path=XLSX_FILE_PATH)
    exporter.export(sheet_name="Test", root_dir=XLSX_FILE_DIR)

    print("")

    # エクスポート先がディレクトリではない場合
    exporter.export(sheet_name="Master", root_dir=XLSX_FILE_PATH)

    print("")

    exporter.export(sheet_name="Master", root_dir=XLSX_FILE_DIR.parent)
