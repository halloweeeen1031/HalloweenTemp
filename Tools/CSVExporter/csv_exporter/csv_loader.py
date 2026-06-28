"""CSV ファイルをロードするためのモジュール

note: 
        
Copyright (C) Halloween
"""

import pandas as pd

from pathlib import Path
from typing  import Final
# ------------------------------------------------------------------------------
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