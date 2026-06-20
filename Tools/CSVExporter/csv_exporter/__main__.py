"""エントリポイント

Copyright (C) Halloween
"""

from .binary_converter import BinaryConverter
from .csv_exporter     import CSVExporter 
from .thread           import ParallelExecutor

from pathlib import Path
# ------------------------------------------------------------------------------

def main() -> None:
    """メイン関数
    """

    executor: ParallelExecutor = ParallelExecutor()

    src_path: Path   = Path("D:\\project\\Framework\\Halloween\\Data\\Excel\\CharactorStatus.xlsx")
    export_dir: Path = Path("D:\\project\\Framework\\Halloween\\Data\\CSV")

    exporter: CSVExporter = CSVExporter(src_path)
    executor.reserve(lambda: exporter.export("Master", export_dir))

    csv_path: Path    = export_dir / f"[Master]{src_path.stem}.csv"
    convert_dir: Path = Path("D:\\project\\Framework\\Halloween\\Data\\Binary")

    converter: BinaryConverter = BinaryConverter()
    #executor.reserve(lambda: converter.convert(csv_path, convert_dir))

    executor.execute_all()

    print("finish!!!")

if __name__ == "__main__":
    main()