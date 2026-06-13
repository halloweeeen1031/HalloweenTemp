"""エントリポイント

Copyright (C) Halloween
"""

from csv_exporter import CSVExporter 

from pathlib import Path
# ------------------------------------------------------------------------------

def main() -> None:
    """メイン関数
    """

    src_path: Path = Path("D:\\project\\Framework\\Halloween\\Data\\Excel\\CharactorStatus.xlsx")
    dst_dir: Path  = Path("D:\\project\\Framework\\Halloween\\Data\\CSV")

    exporter: CSVExporter = CSVExporter(src_path)
    exporter.export("Master", dst_dir)

if __name__ == "__main__":
    main()