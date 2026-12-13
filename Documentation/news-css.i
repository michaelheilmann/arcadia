div.news-item {
  display: flex;
  flex-direction: row;
}

.news {
  display: flex;
  flex-direction: column;
  row-gap: 6rem;
  column-gap: 6rem;
}

.news-item-body {
  margin-top: 0.25rem;
}

.news-item-header > h2 {
  margin: 0 !important;
  margin-right: 2rem !important;
}

/* Landing-page news teasers. */
body.my-index-page-1 div.news-band {
  box-sizing: border-box;
  width: 100%;
  max-width: 78rem;
  margin-inline: auto;
  padding: 0 2rem 2rem;

  & > h2 {
    font-size: var(--h4-font-size);
    margin: 0 0 0.75rem;
  }
}

body.my-index-page-1 ul.news-latest {
  list-style: none;
  margin: 0;
  padding: 0;

  & > li {
    display: flex;
    align-items: baseline;
    gap: 1rem;
    padding: 0.75rem 0;
    border-top: 1px solid var(--content-panel-border);
  }
  & > li > a {
    flex: 0 0 8rem;
    text-decoration: none;
  }
  & > li > span {
    flex-grow: 1;
  }
}

@@media (max-width: 64rem) {
  body.my-index-page-1 div.news-band {
    padding: 0 1rem 1rem;
    overflow-wrap: anywhere;
  }
  body.my-index-page-1 ul.news-latest > li {
    flex-direction: column;
    gap: 0.25rem;
    & > a {
      flex-basis: auto;
    }
  }
}

@@media (max-width: 64rem) {
  body.my-content-page-1 div.news-item {
    flex-direction: column;
  }
}
