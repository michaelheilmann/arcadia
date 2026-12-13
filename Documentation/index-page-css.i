/* Shared landing-page layout, banner and navigation. */
body.my-index-page-1 {
  & > header {
    box-sizing: border-box;
    display: flex;
    flex-direction: row;
    align-items: center;
    gap: 1rem;
    padding-inline: max(1rem, calc((100% - 74rem) / 2));
  }
  & > header > .banner {
    flex-grow: 1;
    padding: 1.5rem 0;
    font-size: 1rem;
  }
  & > header > .banner h1 {
    margin: 0;
    font-size: var(--h1-font-size);
    line-height: 1.2;
  }
  & > header nav ul {
    display: flex;
    flex-wrap: wrap;
    gap: 1rem;
    list-style: none;
  }
  & > main {
    box-sizing: border-box;
    display: grid;
    grid-template-columns: minmax(0, 1.1fr) minmax(0, 1.45fr) minmax(0, 0.8fr);
    align-items: stretch;
    align-content: start;
    gap: 1.5rem;
    flex-grow: 1;
    width: 100%;
    max-width: 78rem;
    margin-inline: auto;
    padding: 2rem;
  }
  & a:hover {
    text-decoration: underline;
  }
  & a:focus-visible {
    outline: 3px solid var(--content-panel-focus);
    outline-offset: 3px;
  }
  & > :is(header, footer) a:focus-visible {
    outline-color: var(--header-link-color);
  }
}

body.my-subindex-page-1 > header {
  flex-direction: column;
  align-items: flex-start;
  gap: 0;
}

body.my-subindex-page-1 > header > .breadcrumbs {
  padding-top: 1rem;
}

body.my-index-page-1 header a,
body.my-index-page-1 footer p,
body.my-index-page-1 footer a,
body.my-content-page-1 footer a,
body.my-error-page-1 footer a {
  text-decoration: none;
  font-size: var(--default-font-size);
}

@@media (max-width: 64rem) {
  body.my-index-page-1 {
    & > header {
      flex-direction: column;
      align-items: flex-start;
      gap: 0;
      padding-bottom: 1rem;
      overflow-wrap: anywhere;
    }
    & > main {
      grid-template-columns: minmax(0, 1fr);
      gap: 1rem;
      padding: 1rem;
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
