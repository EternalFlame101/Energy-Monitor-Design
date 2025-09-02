import threading, queue
from typing import Dict, Any, List, Optional

class EventBus:
    def __init__(self):
        self._lock = threading.Lock()
        self._subs: List[queue.Queue] = []
        self._latest: Optional[Dict[str, Any]] = None

    def publish(self, msg: Dict[str, Any]):
        with self._lock:
            self._latest = msg
            subs = list(self._subs)
        for q in subs:
            try:
                q.put_nowait(msg)
            except queue.Full:
                pass

    def subscribe(self, maxsize=200) -> queue.Queue:
        q = queue.Queue(maxsize=maxsize)
        with self._lock:
            # immediately seed with latest if available
            if self._latest is not None:
                try: q.put_nowait(self._latest)
                except queue.Full: pass
            self._subs.append(q)
        return q

    def unsubscribe(self, q: queue.Queue):
        with self._lock:
            if q in self._subs:
                self._subs.remove(q)

    def latest(self) -> Optional[Dict[str, Any]]:
        with self._lock:
            return self._latest

bus = EventBus()