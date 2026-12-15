(() => {
  const fontPath = new URL("../../assets/vendor/mathjax/mathjax-newcm-font", document.currentScript.src).href;

  // SVG output draws glyphs as paths, so math stays readable when web fonts are blocked.
  window.MathJax = {
    output: {
      fontPath
    },
    svg: {
      fontCache: "global",
      displayOverflow: "scroll"
    },
    startup: {
      typeset: false,
      pageReady() {
        let pending = Promise.resolve();
        document$.subscribe(() => {
          pending = pending
            .then(() => {
              MathJax.typesetClear();
              return MathJax.typesetPromise();
            })
            .catch(error => console.error("MathJax could not typeset the page:", error));
        });
        return MathJax.startup.defaultPageReady();
      }
    }
  };
})();
