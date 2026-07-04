"""エントリポイント

note:
    ・Python ThreadPoolExecutorの基本 #MultiThread - Qiita
        https://qiita.com/kotai2003/items/2ac0b31245bb0d59a7ec
    ・PythonでThreadPoolExecutorを使ってマルチスレッド処理を実装する
        https://zenn.dev/toriwasa/articles/c7932260d8226e
    ・[Python] 時刻取得まとめ：用途別の最適な方法 #ライブラリ - Qiita
        https://qiita.com/molecular_pool/items/cd265f89864dec4e7ca5
    ・【Python】ThreadPoolExecutorとProcessPoolExecutorの比較 #concurrent.futures - Qiita
        https://qiita.com/oizumi-yuta/items/5cb37747b22e2fb21f42
    ・Python並列処理 Lockについて #Python - Qiita
        https://qiita.com/haru24/items/1a992c70bc083578cefa
        
Copyright (C) Halloween
"""

import concurrent.futures
import threading

from typing import Any, Callable
# ------------------------------------------------------------------------------
class ParallelExecutor:
    """並列処理を行うためのクラス

    複数のスレッドで処理を行います。

    Attributes:
        _tasks: list[Callable[[], Any]]: 並列で実行するタスクのリスト
        _lock: threading.Lock:           ロック

    """

    def __init__(self) -> None:
        """コンストラクタです。

        """

        self._tasks: list[Callable[[], Any]] = []
        self._lock: threading.Lock           = threading.Lock()

    @staticmethod
    def _try_get_result(future: concurrent.futures.Future) -> Any:
        """タスクの実行結果を取得します。

        Args:
            future (concurrent.futures.Future): 非同期実行するタスク

        Returns:
            Any: タスクの戻り値
        """

        try:
            return future.result()
        
        except Exception as e:
            print(f"[ERROR] 例外が発生しました。\n >> {e}")

        return None
        
    def reserve(self, task: Callable[[], Any]) -> None:
        """タスクを予約します。

        Args:
            task (Callable[[], Any]): 並列で行いたいタスク

        Raises:
            TypeError: 呼び出し可能なタスクが渡されていない場合
        """

        if not callable(task):
            raise TypeError(f"[ERROR] 呼び出し可能なタスクを予約してください。\n >> arg: {task}")

        with self._lock:
            self._tasks.append(task)

    def execute_all(self, thread_num: int = 5, timeout_sec: float = 60.0) -> None:
        """予約したタスクを全て実行します。

        Args:
            thread_num (int, optional):    スレッド数 (デフォルトは 5 つ)
            timeout_sec (float, optional): 制限時間 (デフォルトは 60 秒)

        Raises:
            ValueError: スレッド数が 0 以下の場合
        """

        if thread_num <= 0:
            raise ValueError("使用するスレッド数は 0 より大きい値にしてください。")

        # 予約したタスクを取り出す
        tasks: list[Callable[[], Any]] = []
        with self._lock:
            tasks = list(self._tasks)
            self._tasks.clear()

        if not tasks:
            print("[INFO] 実行するタスクがありません。")
            return

        with concurrent.futures.ThreadPoolExecutor(max_workers=thread_num) as executor:
            
            futures: list[concurrent.futures.Future] = [executor.submit(task) for task in tasks]
            try:
                for future in concurrent.futures.as_completed(fs=futures, timeout=timeout_sec):
                    self._try_get_result(future)

            except concurrent.futures.TimeoutError:
                
                unfinished_tasks: list[concurrent.futures.Future] = [f for f in futures if not f.done()]
                print(f"[ERROR] タイムアウトしました。\n >> 未完了なタスクは {len(unfinished_tasks)} つです。")

            except Exception as e:
                print(f"[ERROR] 例外が発生しました。{e} {future}")