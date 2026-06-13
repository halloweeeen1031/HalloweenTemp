"""エントリポイント

Copyright (C) Halloween
"""

from csv_exporter import CSVExporter 

from pathlib import Path
# ------------------------------------------------------------------------------

def main() -> None:
    """メイン関数
    """

    path: Path = "D:\\project\\Framework\\Halloween\\Data\\Excel\\CharactorStatus.xlsx"

    exporter: CSVExporter = CSVExporter(path, "Master")
    exporter.export()

if __name__ == "__main__":
    main()