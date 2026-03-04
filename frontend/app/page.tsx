"use client";

import { useEffect, useState } from "react";

type Item = {
  brand: string;
  id: string;
  in_price: number;
  out_price: number;
  storage: number;
};

type ApiResponse =
  | {
      success: true;
      goods: Item[];
    }
  | {
      success: false;
      error: string;
    };

export default function Home() {
  const [data, setData] = useState<Item[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);
  const [restockingId, setRestockingId] = useState<string | null>(null);
  const [message, setMessage] = useState<string | null>(null);

  useEffect(() => {
    const fetchItems = async () => {
      try {
        const res = await fetch("http://127.0.0.1:8000/items");
        if (!res.ok) {
          throw new Error(`HTTP ${res.status}`);
        }
        const json: ApiResponse = await res.json();
        if ("success" in json && json.success) {
          setData(json.goods);
        } else if ("error" in json) {
          setError(json.error);
        } else {
          setError("未知返回格式");
        }
      } catch (err: any) {
        setError(err.message || "请求失败");
      } finally {
        setLoading(false);
      }
    };

    fetchItems();
  }, []);

  const handleRestock = async (id: string) => {
    setMessage(null);
    setError(null);
    setRestockingId(id);
    try {
      const res = await fetch("http://127.0.0.1:8000/restock", {
        method: "POST",
        headers: {
          "Content-Type": "application/json"
        },
        body: JSON.stringify({ id, amount: 10 })
      });
      if (!res.ok) {
        throw new Error(`补货失败: HTTP ${res.status}`);
      }
      const json = await res.json();
      if (json && json.success) {
        setMessage(`已为商品 ${id} 提交请求。`);
      } else {
        setError(json?.message || "补货请求未成功。");
      }
    } catch (e: any) {
      setError(e.message || "补货请求失败。");
    } finally {
      setRestockingId(null);
    }
  };

  return (
    <main className="relative flex min-h-screen flex-col items-center justify-center bg-gradient-to-br from-slate-950 via-slate-900 to-slate-950 px-4 py-10 text-white">
      <div className="pointer-events-none absolute inset-0 bg-[radial-gradient(circle_at_top,_rgba(148,163,253,0.22),_transparent_55%),radial-gradient(circle_at_bottom,_rgba(94,92,255,0.16),_transparent_55%)]" />
      <div className="w-full max-w-5xl">
        <header className="mb-8 text-center">
          <h1 className="bg-gradient-to-r from-purple-400 via-fuchsia-400 to-purple-500 bg-clip-text text-4xl font-semibold tracking-tight text-transparent">
            超市库存控制台
          </h1>
          <p className="mt-3 text-sm text-slate-300">
            数据来源：FastAPI · C 语言超市管理系统
          </p>
        </header>

        <section className="relative overflow-hidden rounded-3xl border border-white/10 bg-white/5 p-6 shadow-[0_18px_45px_rgba(0,0,0,0.65)] backdrop-blur-2xl">
          <div className="pointer-events-none absolute inset-0 bg-gradient-to-tr from-purple-500/10 via-transparent to-fuchsia-500/10" />

          <div className="relative space-y-4">
            {message && (
              <div className="rounded-xl border border-emerald-500/40 bg-emerald-500/10 px-4 py-3 text-sm text-emerald-200">
                {message}
              </div>
            )}

            {error && (
              <div className="rounded-xl border border-red-500/40 bg-red-500/10 px-4 py-3 text-sm text-red-200">
                加载或操作失败：{error}
              </div>
            )}

            {loading && (
              <div className="flex items-center justify-center py-10 text-slate-300">
                <div className="mr-3 h-4 w-4 animate-spin rounded-full border-2 border-purple-400 border-t-transparent" />
                正在加载商品列表…
              </div>
            )}

            {!loading && !error && data.length === 0 && (
              <div className="py-10 text-center text-sm text-slate-300">
                当前没有任何商品，请先在后端初始化库存。
              </div>
            )}

            {!loading && !error && data.length > 0 && (
              <div className="grid gap-5 sm:grid-cols-2 lg:grid-cols-3">
                {data.map((item) => (
                  <div
                    key={item.id}
                    className="group flex flex-col justify-between rounded-3xl border border-white/10 bg-gradient-to-br from-white/12 via-white/5 to-white/8 p-5 shadow-[0_12px_35px_rgba(0,0,0,0.55)] backdrop-blur-xl transition-all duration-300 hover:-translate-y-1.5 hover:border-purple-400/80 hover:shadow-[0_20px_60px_rgba(0,0,0,0.8)]"
                  >
                    <div>
                      <div className="mb-1 flex items-center justify-between">
                        <h2 className="text-sm font-semibold text-white sm:text-base">
                          {item.brand}
                        </h2>
                        <span className="rounded-full bg-purple-500/20 px-2.5 py-0.5 text-[10px] text-purple-200 sm:text-xs">
                          ID: {item.id}
                        </span>
                      </div>
                      <p className="text-[11px] text-slate-300">
                        进价：¥{item.in_price.toFixed(2)}
                      </p>
                    </div>

                    <div className="mt-4 flex items-end justify-between">
                      <div>
                        <div className="text-xs uppercase tracking-wide text-slate-400">
                          售价
                        </div>
                        <div className="mt-0.5 text-xl font-semibold text-purple-300 sm:text-2xl">
                          ¥{item.out_price.toFixed(2)}
                        </div>
                      </div>
                      <div className="text-right">
                        <div className="text-xs text-slate-400">库存</div>
                        <div className="mt-0.5 text-sm font-medium text-slate-100">
                          {item.storage}
                        </div>
                      </div>
                    </div>

                    <button
                      onClick={() => handleRestock(item.id)}
                      disabled={restockingId === item.id}
                      className="mt-5 inline-flex items-center justify-center rounded-full bg-purple-600 px-4 py-2 text-xs font-medium text-white shadow-lg transition-transform duration-150 ease-out hover:bg-purple-500 hover:shadow-[0_10px_30px_rgba(88,28,135,0.65)] active:scale-95 disabled:cursor-not-allowed disabled:bg-purple-900/70 disabled:shadow-none"
                    >
                      {restockingId === item.id ? "购买中…" : "购买"}
                    </button>
                  </div>
                ))}
              </div>
            )}
          </div>
        </section>
      </div>
    </main>
  );
}

