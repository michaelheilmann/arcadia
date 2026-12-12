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

/* 2026 <index page> the landing page. */

div.banner h1 {
  margin: 0;
  font-size: var(--h3-font-size);
}

body.my-index-page-1 div.news-band {
  flex-grow: 0;
  display: flex;
  flex-direction: column;
  padding-left: 2rem;
  padding-right: 2rem;
  padding-bottom: 2rem;

  & > h2 {
    margin: 2rem 0 1rem 0;
    padding-top: 1rem;
    border-top-style: solid;
    border-top-width: 1px;
  }
}

body.my-index-page-1 ul.news-latest {
  list-style: none;
  margin: 0;
  padding: 0;

  & > li {
    display: flex;
    flex-direction: row;
    align-items: baseline;
    margin-bottom: 0.5rem;
  }

  & > li > a {
    flex-grow: 0;
    flex-basis: 10rem;
    text-decoration: none;
  }

  & > li > span {
    flex-grow: 1;
  }
}

@@media (max-width: 64rem) {
  body.my-index-page-1 div.news-band {
    padding-inline: 1rem;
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
