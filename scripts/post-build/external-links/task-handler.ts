import { HTMLElement } from "node-html-parser";

import { TaskHandler } from "../html-postprocess.js";

const rawSiteUrl =
  process.env.SITE_URL ||
  (process.env.VERCEL_PROJECT_PRODUCTION_URL
    ? `https://${process.env.VERCEL_PROJECT_PRODUCTION_URL}`
    : process.env.VERCEL_URL
      ? `https://${process.env.VERCEL_URL}`
      : "https://vietnamese-oi-wiki.vercel.app/");
const ROOT_URL = new URL(rawSiteUrl);

export const taskHandler = new (class implements TaskHandler<void> {
  async process(document: HTMLElement) {
    document.getElementsByTagName("a").forEach(element => {
      const href = element.getAttribute("href");
      if (new URL(href, ROOT_URL).origin !== ROOT_URL.origin) {
        if ((element.getAttribute("target") || "").trim() === "") {
          element.setAttribute("target", "_blank");
        }
      }
    });
  }
})();
