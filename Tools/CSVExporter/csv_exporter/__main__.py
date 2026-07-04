"""エントリポイント

note:
    ・Python, pathlibでディレクトリ（フォルダ）の作成・削除 | note.nkmk.me
        https://note.nkmk.me/python-pathlib-mkdir-rmdir/
    ・Python: functools.partial() で関数やメソッドを部分適用する - CUBE SUGAR CONTAINER
        https://blog.amedama.jp/entry/2015/11/28/000432
    ・Python, pathlibでファイル一覧を取得（glob, iterdir） | note.nkmk.me
        https://note.nkmk.me/python-pathlib-iterdir-glob/

Copyright (C) Halloween
"""

from .binary_converter      import BinaryConverter
from .csv_exporter          import CSVExporter
from .source_file_generator import SourceFileGenerator
from .thread                import ParallelExecutor

import pandas as pd

from functools import partial
from pathlib import Path
# ------------------------------------------------------------------------------

class Converter:
    """Excel ファイルを必要なファイルへコンバートするクラスです。

    Excel ファイルのシートをもとに、以下のファイルが自動生成されます。
    ・CSV ファイル
    ・バイナリファイル
    ・ヘッダーファイル

    Attributes:
        _exporter (CSVExporter):          CSV ファイルへエクスポートするクラス
        _converter (BinaryConverter):     バイナリファイルへコンバートするクラス
        _generator (SourceFileGenerator): ヘッダーファイルを自動生成するクラス
        _executor (ParallelExecutor):     並列実行するクラス
        _root_dir (Path):                 作業ディレクトリのルート

    """

    def __init__(self, xlsx_path: Path, root_dir: Path) -> None:
        """コンストラクタです。

        Args:
            xlsx_path (Path): コンバート元の Excel ファイルのフルパス
            root_dir (Path):  作業ディレクトリのルート

        Raises:
            FileNotFoundError: コンバート元となる Excel ファイルがない場合 or 作業ディレクトリがない場合

        """

        if not (xlsx_path.exists() and xlsx_path.is_file()):
            raise FileNotFoundError(f"コンバート元の Excel ファイルが見つかりません。\n >> {xlsx_path}")

        if not (root_dir.exists() and root_dir.is_dir()):
            raise FileNotFoundError(f"作業ディレクトリが見つかりません。\n >> {root_dir}")

        self._exporter: CSVExporter          = CSVExporter(xlsx_path=xlsx_path)
        self._converter: BinaryConverter     = BinaryConverter()
        self._generator: SourceFileGenerator = SourceFileGenerator()
        self._executor: ParallelExecutor     = ParallelExecutor()

        self._root_dir: Path = root_dir

    def _convert(self, sheet_name: str) -> None:
        """Excel ファイルのシートを C++ で扱えるように、必要なファイルを自動生成します。
        
        Args:
            sheet_name (str): Excel ファイルに含まれるシートの名前

        """

        # 中間ファイルを自動生成
        csv_path: Path | None = self._exporter.export(sheet_name=sheet_name, root_dir=self._root_dir)
        if csv_path is None:
            return

        # バイナリデータを自動生成
        self._converter.convert(csv_file_path=csv_path, root_dir=self._root_dir)

        # C++ で自動生成したバイナリデータを扱えるようにソースファイルを自動生成
        self._generator.generate(csv_file_path=csv_path, root_dir=self._root_dir)

        print(f"[INFO] コンバートに成功しました。[{sheet_name}]")

    def convert_all(self, sheet_names: list[str]) -> None:
        """各シートをコンバートします。

        Args:
            sheet_names (list[str]): コンバートする Excel ファイルのシート名のリスト
        """

        for sheet_name in sheet_names:
            self._executor.reserve(partial(self._convert, sheet_name))

        self._executor.execute_all()

def main() -> None:
    """メイン関数
    """

    # ライブラリ側が想定しているディレクトリ構成
    data_dir: Path = Path(Path.cwd() / "../../Data").resolve()
    xlsx_dir: Path = data_dir / "Arch" / "Excel"

    # Excel ディレクトリから Excel ファイルのパスを取得
    xlsx_file_paths: list[Path] = list(xlsx_dir.glob("*.xlsx"))
    if not xlsx_file_paths:
        print("[ERROR] Excel ファイルが見つかりません。")
        return

    for xlsx_path in xlsx_file_paths:

        print(f"[INFO] コンバートを開始します。[{xlsx_path}]\n")

        try:
            excel_file: pd.ExcelFile = pd.ExcelFile(path_or_buffer=xlsx_path)

            # 各ライブラリ層のデータが格納されているディレクトリを取得
            layer_data_dir: Path = xlsx_path.parent.parent

            converter: Converter = Converter(xlsx_path=xlsx_path, root_dir=layer_data_dir)
            converter.convert_all(sheet_names=excel_file.sheet_names)

        except Exception as e:
            print(f"[ERROR] 例外が発生しました。\n >> {e}")

        print(f"\n[INFO] コンバートを完了しました。")

if __name__ == "__main__":
    main()