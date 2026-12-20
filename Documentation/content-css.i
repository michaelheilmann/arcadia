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

@@media (max-width: 70rem) {
  body.my-content-page-1:has(> main > .right-column > .contents-panel) > header > .contents-jump:not([hidden]) {
    display: inline;
    text-decoration: underline;
  }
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
    & > main > .right-column > nav {
      border-top: 1px solid;
    }
    & > main > .right-column nav a:hover {
      text-decoration: underline;
    }
  }
}

/* Shared contents disclosure, based on the specification panel. */
body.my-content-page-1 details.contents-panel {
  box-sizing: border-box;
  min-width: 0;
  overflow-wrap: anywhere;
  line-height: 1.65;
  border: 1px solid var(--content-panel-border);
  border-radius: 4px;
  padding: 1rem;
  background: var(--content-panel-surface);

  & summary {
    cursor: pointer;
    font-weight: bold;
  }
  & nav {
    padding: 0;
  }
  & nav ul {
    list-style: none;
    margin: 1rem 0 0;
    padding: 0;
  }
  & nav ul > li {
    margin: 0 0 0.5rem;
  }
  & nav ul ul {
    padding-left: 1rem;
  }
  & nav a {
    text-decoration: none;
  }
  & nav a:hover {
    text-decoration: underline;
  }
  & :focus-visible {
    outline: 3px solid var(--content-panel-focus);
    outline-offset: 3px;
  }
}

/* Definition lists used for concepts, terms, and other named descriptions. */
dl.definition-list {
  margin-block: 1rem;
}

dl.definition-list > dt {
  font-weight: bold;
}

dl.definition-list > dd {
  margin-block-start: 0.25rem;
  margin-inline-start: 1.5rem;
}

dl.definition-list > dd + dt {
  margin-block-start: 1rem;
}

/* Tables presenting structured documentation data. */
table.data-table {
  width: 100%;
  margin-block: 1rem;
  border-collapse: collapse;
  overflow-wrap: anywhere;
}

table.data-table > :is(thead, tbody, tfoot) > tr > :is(th, td) {
  padding: 0.5rem 0.75rem;
  text-align: start;
  vertical-align: top;
  border-bottom: 1px solid var(--content-panel-border);
}

table.data-table > thead > tr > th {
  border-bottom-width: 2px;
}
