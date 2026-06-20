"""エントリポイント

note:
    ・Python, pathlibでディレクトリ（フォルダ）の作成・削除 | note.nkmk.me
        https://note.nkmk.me/python-pathlib-mkdir-rmdir/
    ・Python: functools.partial() で関数やメソッドを部分適用する - CUBE SUGAR CONTAINER
        https://blog.amedama.jp/entry/2015/11/28/000432

Copyright (C) Halloween
"""

from .binary_converter import BinaryConverter
from .csv_exporter     import CSVExporter 
from .thread           import ParallelExecutor

from functools import partial
from pathlib import Path
# ------------------------------------------------------------------------------

class Converter:
    """Excel ファイルをバイナリファイルへコンバートするクラスです。

    Attributes:
        exporter (CSVExporter):      CSV ファイルへエクスポートするクラス
        converter (BinaryConverter): バイナリファイルへコンバートするクラス
        xlsx_path (Path):            Excel ファイルのパス
        csv_dir (Path):              CSV ファイルを出力するディレクトリ
        binary_dir (Path):           バイナリファイルを出力するディレクトリ

    """

    def __init__(self, xlsx_path: Path, output_dir: Path) -> None:
        """コンストラクタです。

        必要に応じて、作業ディレクトリを作成します。

        Args:
            xlsx_path (Path):  コンバート元の Excel ファイルのフルパス
            output_dir (Path): コンバート先のディレクトリ

        Raises:
            FileExistsError: コンバート元となる Excel ファイルがない場合

        """

        if not xlsx_path.exists() or not xlsx_path.is_file():
            raise FileNotFoundError(f"コンバート元の Excel ファイルが見つかりません。\n >> {xlsx_path}")

        # ファイル出力の準備
        self.exporter: CSVExporter      = CSVExporter(xlsx_path)
        self.converter: BinaryConverter = BinaryConverter()

        # 各ファイルの出力先
        self.xlsx_path: Path  = xlsx_path
        self.csv_dir: Path    = output_dir / "CSV"
        self.binary_dir: Path = output_dir / "Binary"

        # コンバート先となるサブディレクトリを作成する
        self.csv_dir.mkdir(parents=True, exist_ok=True)
        self.binary_dir.mkdir(parents=True, exist_ok=True)

    def _convert(self, sheet_name: str) -> None:
        """Excel ファイルのシートをバイナリファイルへコンバートします。

        Args:
            sheet_name (str): Excel ファイルに含まれるシートの名前

        """

        # Excel ファイルを CSV ファイルへエクスポート
        csv_path: Path | None = self.exporter.export(sheet_name, self.csv_dir)
        if (csv_path is None) or (not csv_path.exists()):
            raise RuntimeError(f"CSV ファイルのエクスポートに失敗しました。\n >> {self.xlsx_path}: {sheet_name}")

        # CSV ファイルをバイナリファイルへコンバート
        self.converter.convert(csv_path, self.binary_dir)

        print(f"[INFO] コンバートに成功しました。{self.xlsx_path}: {sheet_name}")

    def convert_all(self, sheet_names: list[str]) -> None:
        """各シートをバイナリファイルへコンバートします。

        Args:
            sheet_names (list[str]): コンバートする Excel ファイルのシート名のリスト
        """

        executor: ParallelExecutor = ParallelExecutor()

        for sheet_name in sheet_names:
            executor.reserve(partial(self._convert, sheet_name))

        executor.execute_all()

def main() -> None:
    """メイン関数
    """

    try:
        xlsx_path: Path   = Path(r"D:\project\Framework\Halloween\Data\Excel\CharactorStatus.xlsx")
        output_path: Path = xlsx_path.parent.parent

        converter: Converter = Converter(xlsx_path, output_path)
        
        sheet_name: str = "Master"
        converter.convert_all([sheet_name])
    
    except Exception as e:
        print(f"[ERROR] 例外が発生しました。\n >> {e}")

if __name__ == "__main__":
    main()