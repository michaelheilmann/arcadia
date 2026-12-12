/* The following are used for index and subindex pages. */

body.my-subindex-page-1 header {
  background-color: var(--header-background-color);
  display: flex;
  flex-direction: column;
  padding-right: 16px;
  font-size: 1rem;
}

body.my-subindex-page-1 header a {
  text-decoration: none;
}


body.my-index-page-1 header a,
body.my-index-page-1 div.entries a,
body.my-index-page-1 footer p,
body.my-index-page-1 footer a,
body.my-content-page-1 footer a,
body.my-error-page-1 footer a {
  text-decoration: none;
  font-size: var(--default-font-size);
}

body.my-index-page-1 div.entries {
  display:flex;
  flex-direction:column;
}

div.banner {
  font-size: var(--h3-font-size);
  flex-grow: 0;
  display: flex;
  flex-direction: column;
  padding: 2rem;
}


body.my-index-page-1 header div.right-column ul {
  list-style: none;
  display: flex;
  flex-direction: row;
  gap: 1rem;
}

body.my-index-page-1 header div.right-column ul li {
  display: inline;
}

body.my-subindex-page-1 header div.navigation.breadcrumbs {
  padding-top: 2rem;
  padding-left: 2rem;
}

@@media (max-width: 64rem) {
  body.my-index-page-1 {
    & > header > .banner {
      padding: 1rem;
    }
    & > header > .right-column ul {
      flex-wrap: wrap;
    }
  }
  body.my-subindex-page-1 header div.navigation.breadcrumbs {
    padding: 1rem 1rem 0;
  }
}
