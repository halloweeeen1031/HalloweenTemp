"""CSV ファイルをロードするためのモジュール

note: 
    ・Pythonで構造体みたいなデータを扱いたいときに標準で使える候補
        https://zenn.dev/enken/articles/enken-python-struct
    ・Python3.7以上のデータ格納はdataclassを活用しよう #Python - Qiita
        https://qiita.com/ttyszk/items/01934dc42cbd4f6665d2
        
Copyright (C) Halloween
"""

import pandas as pd

from dataclasses import dataclass
from pathlib     import Path
from typing      import Any, Final, Iterator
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

    def try_load(self, file_path: Path) -> pd.DataFrame | None:
        """CSV ファイルをロードします。

        ロード済みの CSV ファイルはキャッシュを返します。

        Args:
            file_path (Path): CSV ファイルのパス

        Returns:
            pd.DataFrame | None: ロードに成功した場合は DataFrame 、それ以外の場合は None
        """

        # キーは必ずフルパスにする
        file_path = file_path.resolve()

        if not file_path.is_file():
            print(f"[ERROR] ロードする CSV ファイルが見つかりません。\n >> {file_path}")
            return None

        if file_path in self._loaded_df_dic:
            return self._loaded_df_dic[file_path]

        # 新規で CSV ファイルをロードする
        try:
            self._loaded_df_dic[file_path] = pd.read_csv(filepath_or_buffer=file_path)
            
            print(f"[Info] CSV ファイルのロードに成功しました。[{file_path}]")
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

# ------------------------------------------------------------------------------
if __name__ == "__main__":

    CSV_FILE_DIR: Final[Path] = Path(r"..\..\..\Data\Arch\CSV") # CSV ファイルが格納されているディレクトリ

    loader: CSVLoader = CSVLoader()

    # 存在しない CSV ファイルをロードしようとした場合
    loader.try_load(CSV_FILE_DIR / "Test.csv")

    print("")

    df: pd.DataFrame = loader.try_load(CSV_FILE_DIR / "CharactorStatusMaster.csv")
    print(df)

    print("")

    df = loader.try_load(CSV_FILE_DIR / "CharactorStatusMaster.csv")
    print(df)

    print("")

    schemata: list[ColumnSchema] = loader.get_schemata(CSV_FILE_DIR / "CharactorStatusMaster.csv")
    print(schemata)