from os import PathLike
from typing import Iterable, Optional, Union

ArgItem = Union[str, PathLike[str]]
ArgsInput = Optional[Union[ArgItem, Iterable[ArgItem]]]

def version(dll_path: Optional[str] = None) -> str: ...
def dll_path(dll_path: Optional[str] = None) -> str: ...
def build_args(
    args: ArgsInput = None,
    *,
    open_file: Optional[str] = None,
    script_file: Optional[str] = None,
    step_delay_ms: Optional[int] = None,
    auto_exit: bool = False,
) -> list[str]: ...
def launch(
    args: ArgsInput = None,
    *,
    open_file: Optional[str] = None,
    script_file: Optional[str] = None,
    step_delay_ms: Optional[int] = None,
    auto_exit: bool = False,
    dll_path: Optional[str] = None,
) -> int: ...
