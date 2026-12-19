/* Shared viewport layout for index, content and error pages. */
body.my-index-page-1,
body.my-content-page-1,
body.my-error-page-1 {
  font-family: var(--font-family-sans);
  display: flex;
  flex-direction: column;
  min-height: 100vh;
  margin: 0;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

body.my-error-page-1,
body.my-content-page-1 {
  & header {
    display: flex;
    flex-direction: row;
    padding-left: 16px;
    padding-right: 16px;
    padding-top: 4px;
    padding-bottom: 4px;
    & a {
      text-decoration: none;
    }
  }
}

/*
body.my-error-page-1 main,
body.my-content-page-1 main,
body.my-error-page-1 footer,
body.my-content-page-1 footer {
  margin-left: 16px;
  margin-right: 16px;
}
*/

body.my-index-page-1,
body.my-error-page-1,
body.my-content-page-1 {
  & > footer {
    border-top-style: solid;
    border-top-width: 1px;
    margin-top: 16px;
    padding-top: 16px;

    & > div {
      flex-grow: 1;
      display: flex;
      flex-direction: column;
      align-items: center;
    }
  }

}

body.my-error-page-1,
body.my-content-page-1 {
  & ul li {
    margin-left: 1rem;
  }
}

body.my-content-page-1 ol li {
  margin-left: 1rem;
}


body.my-error-page-1, body.my-content-page-1 {
  /* Space prose boxes, never their inline or MathJax descendants. */
  & main > .center-column {
    & :is(p, ul, ol):where(:not(:last-child)):not(nav *) {
      margin-bottom: 1rem;
    }
    & :is(ul, ol) > li + li:not(nav *) {
      margin-top: 0.25rem;
    }
    & li > :is(ul, ol):not(nav *) {
      margin-top: 0.25rem;
      margin-bottom: 0;
    }
  }
  /* Retain the existing contents-list rhythm without styling link descendants. */
  & nav :is(ul, ol) > li:not(:last-child) {
    margin-bottom: 1rem;
  }
}

/****************************************************/

/* 2026 <content page> <error page> */
body.my-content-page-1,
body.my-error-page-1 {
  & main {
    flex-grow: 1;
    display: flex;
    flex-direction: row;

    & div.left-column {
      flex-grow: 0;
      width: 24vw;
    }
    & div.center-column {
      flex-grow: 1;
      width: 52vw;
    }
    & div.right-column {
      flex-grow: 0;
      width: 24vw;
    }
  }
}

body.my-index-page-1,
body.my-content-page-1,
body.my-error-page-1 {
  & footer {
    flex-grow: 0;
    display: flex;
    flex-direction: row;
    padding-bottom: 2rem;
    & div.left-column {
      flex-grow:0;
      padding-left: 2rem;
      padding-right: 2rem;
    }
    & div.center-column {
      flex-grow: 1;
    }
    & div.right-column {
      flex-grow: 0;
      display: flex;
      flex-direction: column;
      padding-right: 2rem;
    }
  }
}

/* Allow the shared footer to wrap instead of forcing a viewport-wide row. */
body.my-index-page-1,
body.my-content-page-1,
body.my-error-page-1 {
  & footer {
    flex-wrap: wrap;
    overflow-wrap: anywhere;
  }
}

/* The error message does not need the desktop side columns on narrow screens. */
@@media (max-width: 64rem) {
  body.my-error-page-1 {
    & main {
      & div.left-column,
      & div.right-column {
        display: none;
      }
      & div.center-column {
        width: auto;
        min-width: 0;
        overflow-wrap: anywhere;
      }
    }
  }
}

/* Preserve the specification-owned shell and keep document source order. */
@@media (max-width: 64rem) {
  :where(html:not(:has(> head > link[rel="canonical"][href*="/specifications/"]))) body.my-content-page-1:where(:not(.specification)) {
    & > header {
      flex-wrap: wrap;
      gap: 0.5rem 1rem;
      align-items: baseline;
      overflow-wrap: anywhere;
    }
    & > main {
      flex-direction: column;
      box-sizing: border-box;
      padding-inline: 1rem;
      gap: 1rem;
    }
    & > main > div.left-column,
    & > main > div.center-column,
    & > main > div.right-column {
      width: auto;
      min-width: 0;
      flex-grow: 0;
    }
    & > main > .left-column:empty,
    & > main > .right-column:empty,
    & > main > .right-column:has(> nav:only-child > ul:only-child:not(:has(li))) {
      display: none;
    }
    & > footer {
      flex-direction: column;
      gap: 1rem;
      & > div.left-column,
      & > div.center-column,
      & > div.right-column {
        min-width: 0;
        padding-inline: 1rem;
        align-items: flex-start;
      }
    }
  }
}

/* Shared reading shell for pages with a contents disclosure.
 * The sidebar precedes the article in source order at every viewport. */
body.my-content-page-1 > main:has(> .right-column > .contents-panel) {
  display: grid;
  grid-template-columns: minmax(0, 1fr) 17rem;
  grid-template-rows: 1fr;
  align-items: start;
  gap: 3rem;
  max-width: 78rem;
  margin-inline: auto;
  padding: 2rem;
  box-sizing: border-box;
  width: 100%;

  & > .left-column {
    display: none;
  }
  & > .center-column {
    grid-column: 1;
    grid-row: 1;
    min-width: 0;
    width: auto;
    overflow-wrap: anywhere;
  }
  & > .right-column {
    grid-column: 2;
    grid-row: 1;
    min-width: 0;
    width: auto;
  }
}

@@media (max-width: 70rem) {
  body.my-content-page-1 > main:has(> .right-column > .contents-panel) {
    display: flex;
    flex-direction: column;
    align-items: stretch;
    gap: 1.5rem;
    padding: 1rem;

    & > .center-column,
    & > .right-column {
      width: 100%;
    }
  }
}
