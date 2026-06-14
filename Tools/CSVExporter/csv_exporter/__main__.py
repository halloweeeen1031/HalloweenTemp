"""エントリポイント

Copyright (C) Halloween
"""

from .csv_exporter     import CSVExporter 
from .binary_converter import BinaryConverter

from pathlib import Path
# ------------------------------------------------------------------------------

def main() -> None:
    """メイン関数
    """

    src_path: Path   = Path("D:\\project\\Framework\\Halloween\\Data\\Excel\\CharactorStatus.xlsx")
    export_dir: Path = Path("D:\\project\\Framework\\Halloween\\Data\\CSV")

    exporter: CSVExporter = CSVExporter(src_path)
    exporter.export("Master", export_dir)

    csv_path: Path    = export_dir / f"[Master]{src_path.stem}.csv"
    convert_dir: Path = Path("D:\\project\\Framework\\Halloween\\Data\\Binary")

    converter: BinaryConverter = BinaryConverter()
    converter.convert(csv_path, convert_dir)

if __name__ == "__main__":
    main()