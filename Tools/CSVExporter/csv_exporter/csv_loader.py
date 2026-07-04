"""CSV ファイルをロードするためのモジュール

note: 
    ・Pythonで構造体みたいなデータを扱いたいときに標準で使える候補
        https://zenn.dev/enken/articles/enken-python-struct
    ・Python3.7以上のデータ格納はdataclassを活用しよう #Python - Qiita
        https://qiita.com/ttyszk/items/01934dc42cbd4f6665d2
    ・Python: アンパック代入に対応したクラスを作る #Python - Qiita
        https://qiita.com/tk0miya/items/9e9e2414c0f3336f5c69

Copyright (C) Halloween
"""

import pandas as pd

from dataclasses import dataclass
from pathlib     import Path
from typing      import Any, Final, Generator
# ------------------------------------------------------------------------------
@dataclass(frozen=True)
class ColumnSchema:
    """テーブルデータの列のスキーマ

    Attributes:
        data_type (str): データ型名
        data_name (str): データ名

    """

    data_type: str = "None"
    data_name: str = "None"

    def __iter__(self) -> Generator[str, Any, None]:
        """変数のアンパックをサポートします。

        Yields:
            Generator[str, Any, None]: データ型、データ名
        """

        yield self.data_type
        yield self.data_name

class CSVLoader:
    """CSV ファイルのロードを制御するクラス

    Attributes:
        _loaded_df_dic (dict[Path, pd.DataFrame]): ロードに成功した CSV ファイル辞書

    """

    def __init__(self) -> None:
        """コンストラクタです。
        """

        # 各変数を初期化
        self._loaded_df_dic: dict[Path, pd.DataFrame] = {}

    def try_load(self, csv_file_path: Path) -> pd.DataFrame | None:
        """CSV ファイルをロードします。

        ロード済みの CSV ファイルはキャッシュを返します。

        Args:
            file_path (Path): CSV ファイルのパス

        Returns:
            pd.DataFrame | None: ロードに成功した場合は DataFrame 、それ以外の場合は None
        """

        # キーは必ずフルパスにする
        file_path = csv_file_path.resolve()

        if not file_path.is_file():
            print(f"[ERROR] ロードする CSV ファイルが見つかりません。\n >> {file_path}")
            return None

        if file_path in self._loaded_df_dic:
            return self._loaded_df_dic[file_path]

        # 新規で CSV ファイルをロードする
        try:
            self._loaded_df_dic[file_path] = pd.read_csv(filepath_or_buffer=file_path)
            
            print(f"[INFO] CSV ファイルのロードに成功しました。[{file_path}]")
            return self._loaded_df_dic[file_path]

        except Exception as e:
            print(f"[ERROR] CSV ファイルのロードに失敗しました。\n >> {e}")
            return None
        
    def get_schemata(self, csv_file_path: Path) -> list[ColumnSchema]:
        """テーブルデータの列のスキーマを取得

        Args:
            csv_file_path (Path): CSV ファイルのパス

        Returns:
            list[ColumnSchema]: テーブルデータの列のスキーマリスト
        """

        # キーがフルパスのため
        csv_file_path = csv_file_path.resolve()

        df: pd.DataFrame | None = self._loaded_df_dic.get(csv_file_path)
        if (df is None) or (df.empty):
            print(f"[ERROR] テーブルデータがロードできていません。\n >> {csv_file_path}")
            return []

        schema_tuple      = next(df.itertuples(index=False))
        schema_items: list[tuple[str, str]] = schema_tuple._asdict().items()
        return [
            ColumnSchema(data_type=data_type, data_name=data_name) 
            for data_name, data_type in schema_items
        ]
    
    def get_tuples(self, csv_file_path: Path) -> list[tuple]:
        """テーブルデータの実データのリストを取得します。

        データ型の行を除いた実データ (1 行分のデータ) のリストを返します。

        Args:
            csv_file_path (Path): CSV ファイルのパス

        Returns:
            list[tuple]: 実データのリスト
        """

        # キーがフルパスのため
        csv_file_path = csv_file_path.resolve()

        df: pd.DataFrame | None = self._loaded_df_dic.get(csv_file_path)
        if (df is None) or (len(df) <= 1):
            print(f"[ERROR] テーブルデータがロードできていません。\n >> {csv_file_path}")
            return []

        # データ型の次の行から走査
        tuples: list[tuple] = list(df.iloc[1:].itertuples(index=False))
        return tuples

# ------------------------------------------------------------------------------
if __name__ == "__main__":

    CSV_FILE_DIR: Final[Path]  = Path(r"..\..\..\Data\Arch\CSV") # CSV ファイルが格納されているディレクトリ
    CSV_FILE_PATH: Final[Path] = CSV_FILE_DIR / "CharactorStatusMaster.csv"

    loader: CSVLoader = CSVLoader()

    # 存在しない CSV ファイルをロードしようとした場合
    loader.try_load(csv_file_path=CSV_FILE_DIR / "Test.csv")

    print("")

    df: pd.DataFrame = loader.try_load(csv_file_path=CSV_FILE_PATH)
    print(df)

    print("")

    df = loader.try_load(csv_file_path=CSV_FILE_PATH)
    print(df)

    print("")

    schemata: list[ColumnSchema] = loader.get_schemata(csv_file_path=CSV_FILE_PATH)
    print(schemata)

    print("")

    tuples: list[tuple] = loader.get_tuples(csv_file_path=CSV_FILE_PATH)
    print(tuples)