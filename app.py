from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
import json
import subprocess
from typing import Any, Dict
from pydantic import BaseModel


app = FastAPI(title="Supermarket Management API")

# 允许前端（Next.js 3000 端口）跨域访问
app.add_middleware(
    CORSMiddleware,
    allow_origins=["http://127.0.0.1:3000", "http://localhost:3000"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)


def run_supermarket_json_list() -> Dict[str, Any]:
    """
    调用 C 程序的 JSON 列表模式：./supermarket json_list
    """
    try:
        result = subprocess.run(
            ["./supermarket", "json_list"],
            capture_output=True,
            text=True,
            check=False,
            timeout=10,
        )
    except FileNotFoundError as e:
        raise HTTPException(
            status_code=500,
            detail="supermarket 可执行文件不存在，请先编译 C 程序。",
        ) from e
    except subprocess.TimeoutExpired as e:
        raise HTTPException(
            status_code=504,
            detail="调用 supermarket 超时。",
        ) from e

    stdout = result.stdout.strip()
    stderr = result.stderr.strip()

    if result.returncode != 0:
        raise HTTPException(
            status_code=500,
            detail=f"supermarket 返回非零退出码 {result.returncode}: {stderr or stdout}",
        )

    if not stdout:
        raise HTTPException(
            status_code=500,
            detail="supermarket 没有返回任何输出。",
        )

    try:
        data = json.loads(stdout)
    except json.JSONDecodeError as e:
        # 如果 C 程序输出的不是合法 JSON，直接把原始输出返回方便排查
        raise HTTPException(
            status_code=500,
            detail=f"解析 supermarket 输出为 JSON 失败: {e.msg}. 原始输出: {stdout}",
        ) from e

    return data


@app.get("/")
def read_root() -> Dict[str, str]:
    return {"message": "Supermarket Management API is running"}


@app.get("/goods")
def get_goods() -> Dict[str, Any]:
    """
    获取当前库存信息，底层通过 ./supermarket json_list 调用 C 程序。
    """
    return run_supermarket_json_list()


@app.get("/items")
def get_items() -> Dict[str, Any]:
    """
    与 /goods 相同，提供一个 /items 路径以便前端调用。
    """
    return run_supermarket_json_list()


class RestockRequest(BaseModel):
    id: str
    amount: int = 10


@app.post("/restock")
def restock_item(req: RestockRequest) -> Dict[str, Any]:
    """
    补货接口：当前示例仅返回成功，不直接修改 C 层库存。
    后续可以在这里接入 ./supermarket 的补货逻辑。
    """
    return {
        "success": True,
        "message": "Restock request received.",
        "id": req.id,
        "amount": req.amount,
    }

