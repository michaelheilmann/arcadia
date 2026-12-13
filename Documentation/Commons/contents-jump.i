<a class="contents-jump" href="#page-contents">On this page</a>
<script>
  // Keep the native disclosure open without scripting. Both page families
  // use the same source order, layout breakpoint and responsive state.
  document.addEventListener("DOMContentLoaded", function () {
    const panel = document.querySelector("body.my-content-page-1 > main > .right-column > .contents-panel");
    const jump = document.querySelector("body > header > .contents-jump");
    if (!panel) {
      return;
    }
    const summary = panel.querySelector(":scope > summary");
    const narrow = window.matchMedia("(max-width: 70rem)");

    function updateContentsLayout() {
      const active = document.activeElement;
      const focused = panel.contains(active);
      panel.open = !narrow.matches || (focused && active !== summary);
      if (jump) {
        jump.hidden = true;
        if (active === jump) {
          summary.focus({preventScroll: true});
        }
      }
    }

    narrow.addEventListener("change", updateContentsLayout);
    updateContentsLayout();
  });
</script>
