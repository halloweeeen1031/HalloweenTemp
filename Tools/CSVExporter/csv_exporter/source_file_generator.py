""" C++ で扱えるように CSV ファイルから .h / .cpp を自動生成するためのモジュール

note: 
    ・Pythonでファイルの読み込み、書き込み（作成・追記） | note.nkmk.me
        https://note.nkmk.me/python-file-io-open-with/
    ・Pythonで文字列を置換（replace, translate, re.sub, re.subn） | note.nkmk.me
        https://note.nkmk.me/python-str-replace-translate-re-sub/
    ・Python で文字列に変数を埋め込む方法あれこれ #Python - Qiita
        https://qiita.com/niwasawa/items/27641b803db31f93b8e6
    ・［解決！Python］名前付きタプルを使うには（collections.namedtuple編）：解決！Python - ＠IT
        https://atmarkit.itmedia.co.jp/ait/articles/2410/29/news045.html
    ・Pythonで文字列を折り返し・切り詰めして整形するtextwrap | note.nkmk.me
        https://note.nkmk.me/python-textwrap-wrap-fill-shorten/
    ・pathlib --- オブジェクト指向のファイルシステムパス — Python 3.14.6 ドキュメント
        https://docs.python.org/ja/3/library/pathlib.html
        
Copyright (C) Halloween
"""

from .csv_loader import ColumnSchema, CSVLoader

import textwrap

from pathlib     import Path
from string      import Template
from typing      import Callable, Final
# ------------------------------------------------------------------------------
class SourceFileGenerator:
    """CSV ファイルからヘッダーファイルを自動生成するクラス

    C++ で扱えるように CSV ファイルからヘッダーファイルを自動生成します。

    Attributes:
        _csv_loader (CSVLoader): CSV ファイルをロードするクラス

    """

    # クラス名を記述するタグ
    CLASS_NAME_TAG: Final[str] = "class_name"

    # バイナリファイルのパスを記述するタグ
    BIN_FILE_PATH_TAG: Final[str] = "bin_file_path"

    # メンバ変数の取得処理を記述するタグ
    VAR_GETTER_TAG: Final[str] = "var_getter"

    # メンバ変数の名前を記述するタグ
    VAR_NAME_TAG: Final[str] = "var_name"

    # メンバ変数を記述するタグ
    VAR_TAG: Final[str] = "var"

    # テンプレートヘッダーファイル名
    TEMPLATE_H_FILE_NAME: Final[str] = f"${{{CLASS_NAME_TAG}}}.generated.h"

    # インデント
    INDENT: Final[str] = " " * 4

    def __init__(self) -> None:
        """コンストラクタです。
        """

        self._csv_loader: CSVLoader = CSVLoader()

    @staticmethod
    def _try_read_template_file(file_name: str) -> Template | None:
        """テンプレートファイルを読み取ります。

        Args:
            file_name (str): テンプレートファイルの名前

        Returns:
            Template | None: 読み取れた場合はテンプレート、それ以外の場合は None
        """

        try:
            file_path: Path = Path.cwd() / "template" / file_name
            with open(file=file_path, mode="r", encoding="utf-8") as f:
                return Template(template=f.read())
            
        except Exception as e:
            print(f"[ERROR] テンプレートファイルが読み取れませんでした。\n >> {e}")
            return None

    @staticmethod
    def _write_file(file_path: Path, source: str) -> None:
        """ファイルへ書き込みます。

        Args:
            file_path (Path): 書き込み先のファイルのパス
            source (str):     ファイルに書き込む内容

        """

        try:
            with open(file=file_path, mode="w", encoding="utf-8") as f:
                f.write(source)
            
        except Exception as e:
            print(f"[ERROR] ファイルへの書き込みに失敗しました。\n>> {e}")

    @staticmethod
    def _get_var_name(schema: ColumnSchema) -> str:
        """メンバ変数名を取得します。

        Args:
            schema (ColumnSchema): データのスキーマ

        Returns:
            str: メンバ変数名
        """

        return f"m{schema.data_name}"

    @staticmethod
    def _get_var_def(schema: ColumnSchema) -> str:
        """メンバ変数定義の文字列を取得します。

        Args:
            schema (ColumnSchema): データのスキーマ

        Returns:
            str: 文字列形式のメンバ変数定義
        """

        lines: list[str] = []

        # 変数の型を設定
        lines.append(f"{schema.data_type}")

        # 変数名を設定
        lines.append(f"{SourceFileGenerator._get_var_name(schema=schema)}")

        # 変数の初期値を設定
        lines.append("{};")

        return textwrap.indent( text=" ".join(lines), prefix=SourceFileGenerator.INDENT)

    @staticmethod
    def _get_var_getter_def(schema: ColumnSchema) -> str:
        """メンバ変数の取得処理定義の文字列を取得します。

        Args:
            schema (ColumnSchema): データのスキーマ

        Returns:
            str: 文字列形式のメンバ変数の取得処理定義
        """

        lines: list[str] = []

        # 取得処理のシグネチャを設定
        data_type, data_name = schema
        lines.append(f"constexpr {data_type} get{data_name}() const noexcept")

        lines.append("{")

        # 戻り値を設定
        lines.append(f"{SourceFileGenerator.INDENT}return {SourceFileGenerator._get_var_name(schema=schema)};")

        lines.append("}\n")

        return textwrap.indent(text="\n".join(lines), prefix=SourceFileGenerator.INDENT)

    @staticmethod
    def _get_binary_file_path(csv_file_path: Path, layer_dir: Path) -> str:
        """バイナリファイルのパスを取得します。

        CSV ファイルのパスを元に layer_dir からの相対パスを取得します。

        Args:
            csv_file_path (Path): CSV ファイルのパス
            layer_dir (Path):     ライブラリ層のディレクトリ

        Returns:
            str: バイナリファイルのパス
        """

        # CSV ファイルとバイナリファイルは同じ親ディレクトリを想定している
        binary_file_path: Path = csv_file_path.parent.parent / "Binary" / f"{csv_file_path.stem}.bin"
        relative_path: Path    = binary_file_path.relative_to(other=layer_dir, walk_up=True)
        return relative_path.as_posix()

    def generate(self, csv_file_path: Path, root_dir: Path) -> None:

        if not root_dir.is_dir():
            print(f"[ERROR] 自動生成したファイルの格納先が見つかりません。>> [{root_dir}]")
            return
        
        # スキーマを取得するために CSV ファイルをロードする
        if self._csv_loader.try_load(csv_file_path=csv_file_path) is None:
            return

        # テーブルデータのスキーマを取得
        column_schemata: list[ColumnSchema] = self._csv_loader.get_schemata(csv_file_path=csv_file_path)

        # 列スキーマを任意のリストに変換する関数
        to_list: Callable = lambda func: [func(schema) for schema in column_schemata]

        project_dir: Path = root_dir.parent.parent                         # プロジェクトのディレクトリ
        layer_dir: Path   = project_dir / project_dir.name / root_dir.name # ライブラリ層のディレクトリ

        # テンプレートから置換するタグをマッピング
        mapping: dict[str, str] = {
            self.CLASS_NAME_TAG:    csv_file_path.stem,
            self.BIN_FILE_PATH_TAG: self._get_binary_file_path(csv_file_path=csv_file_path, layer_dir=layer_dir),
            self.VAR_GETTER_TAG:    "\n".join(to_list(func=self._get_var_getter_def)),
            self.VAR_NAME_TAG:      ", ".join(to_list(func=self._get_var_name)),
            self.VAR_TAG:           "\n".join(to_list(func=self._get_var_def))
        }

        # ヘッダーファイルの自動生成先ディレクトリを作成
        h_file_dir: Path = layer_dir / "inc" / layer_dir.name / root_dir.parent.name
        h_file_dir.mkdir(exist_ok=True, parents=True)

        # ヘッダーファイル名のテンプレートを取得
        h_file_name: Template = Template(self.TEMPLATE_H_FILE_NAME)

        # ヘッダーファイルのテンプレートを取得
        h_template: Template | None = self._try_read_template_file(file_name=self.TEMPLATE_H_FILE_NAME)
        if h_template is None:
            return

        # ヘッダーファイルを自動生成
        h_file_path: Path = h_file_dir / h_file_name.safe_substitute(mapping)
        h_source: str     = h_template.substitute(mapping)
        self._write_file(file_path=h_file_path, source=h_source)
        print(f"[INFO] ヘッダーファイルを自動生成しました。 [{h_file_path}]")