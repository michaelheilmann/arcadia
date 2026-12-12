body.my-index-page-1,
body.my-error-page-1,
body.my-content-page-1 {
  & h1 {
    margin: var(--h1-margin);
    font-size: var(--h1-font-size);
  }
  & h2 {
    margin: var(--h2-margin);
    font-size: var(--h2-font-size);
  }
  & h3 {
    margin: var(--h3-margin);
    font-size: var(--h3-font-size);
  }
  & h4 {
    margin: var(--h4-margin);
    font-size: var(--h4-font-size);
  }
  & h5 {
    margin: var(--h5-margin);
    font-size: var(--h5-font-size);
  }
  & h6 {
    margin: var(--h6-margin);
    font-size: var(--h6-font-size);
  }
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

body.my-content-page-1 div.right-column nav {
  padding-top: 16px;
  padding-bottom: 16px;
  overflow-x: auto;
}

body.my-content-page-1 div.right-column nav a {
  text-wrap-mode: wrap;
  text-decoration: none;
}



/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* Keep a fallback contents link when scripting is unavailable. */
body.my-content-page-1 > header > .contents-jump {
  display: none;
}

@@media (max-width: 64rem) {
  :where(html:not(:has(> head > link[rel="canonical"][href*="/specifications/"]))) body.my-content-page-1:where(:not(.specification)) {
    & > header > .contents-jump {
      display: inline;
      text-decoration: underline;
    }
    & > header > .contents-jump[hidden] {
      display: none;
    }
    & > main > .contents-panel {
      min-width: 0;
      overflow-wrap: anywhere;
      border: 1px solid currentColor;
      padding: 0.75rem;
    }
    & > main > .contents-panel > summary {
      cursor: pointer;
      font-weight: bold;
    }
    & > main > .contents-panel > nav {
      margin-top: 1rem;
    }
    & > main > .contents-panel > nav a {
      text-decoration: none;
    }
    & > main > .contents-panel > nav a:hover {
      text-decoration: underline;
    }
    & > main > .center-column,
    & > main > .right-column {
      overflow-wrap: anywhere;
    }
    & > main > .center-column pre {
      box-sizing: border-box;
      max-width: 100%;
      overflow-x: auto;
      overflow-wrap: normal;
    }
    & > main > .center-column :is(img, video) {
      max-width: 100%;
      height: auto;
    }
    & > main > .center-column mjx-container[display="true"] {
      max-width: 100%;
      overflow-x: auto;
      overflow-y: hidden;
      overflow-wrap: normal;
    }
    & > main > .center-column table {
      max-width: 100%;
    }
    & > main > .right-column nav {
      border-top: 1px solid;
    }
    & > main > .right-column nav a:hover {
      text-decoration: underline;
    }
  }
}
