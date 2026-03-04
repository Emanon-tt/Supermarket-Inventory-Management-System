import type { Metadata } from "next";
import type { ReactNode } from "react";
import "./globals.css";

export const metadata: Metadata = {
  title: "Meiyi's Supermarket Console",
  description: "Modern UI for C-Language Backend"
};

export default function RootLayout({ children }: { children: ReactNode }) {
  return (
    <html lang="zh-CN">
      <body className="bg-zinc-950 antialiased overflow-x-hidden">
        {children}
      </body>
    </html>
  );
}