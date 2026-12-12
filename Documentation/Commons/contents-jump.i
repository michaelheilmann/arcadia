<a class="contents-jump" href="#page-contents">On this page</a>
<script>
  // Move the existing navigation, rather than duplicate its links or IDs.
  // Without scripting, the original sidebar and jump link remain usable.
  document.addEventListener("DOMContentLoaded", function () {
    const nav = document.getElementById("page-contents");
    const jump = document.querySelector("body > header > .contents-jump");
    if (!nav || !jump) {
      return;
    }
    const sidebar = nav.parentElement;
    const main = sidebar.parentElement;
    const center = main.querySelector(":scope > .center-column");
    if (!center) {
      return;
    }
    const narrow = window.matchMedia("(max-width: 64rem)");
    const panel = document.createElement("details");
    panel.className = "contents-panel";
    const summary = document.createElement("summary");
    summary.textContent = "On this page";
    panel.append(summary);

    function updateContentsLayout() {
      const active = document.activeElement;
      if (narrow.matches) {
        if (panel.parentElement !== main) {
          panel.open = nav.contains(active);
          main.insertBefore(panel, center);
          panel.append(nav);
          if (nav.contains(active)) {
            active.focus({preventScroll: true});
          } else if (active === jump) {
            summary.focus({preventScroll: true});
          }
        }
        jump.hidden = true;
      } else {
        if (panel.parentElement === main) {
          sidebar.append(nav);
          panel.remove();
          if (nav.contains(active)) {
            active.focus({preventScroll: true});
          } else if (active === summary) {
            nav.focus({preventScroll: true});
          }
        }
        jump.hidden = false;
      }
    }

    narrow.addEventListener("change", updateContentsLayout);
    updateContentsLayout();
  });
</script>
