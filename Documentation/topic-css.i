/* Copyright (c) 2024-2025 Michael Heilmann. All rights reserved. */
div.topic div p a {
  font-size: var(--default-font-size);
  text-decoration: none;
}

/* Landing topics use the same surface and border tokens as contents panels. */
body.my-index-page-1 > main > .topic {
  box-sizing: border-box;
  min-width: 0;
  padding: 1.25rem;
  background: var(--content-panel-surface);
  border: 1px solid var(--content-panel-border);
  border-radius: 4px;
  line-height: 1.65;
  overflow-wrap: anywhere;

  & > .header h2 {
    font-size: var(--h5-font-size);
    line-height: 1.35;
    margin: 0;
    font-weight: 650;
  }
  & > .body {
    font-size: 1rem;
    border-top: 1px solid var(--content-panel-border);
    margin-top: 0.75rem;
    padding-top: 0.75rem;
  }
  & p + p,
  & ul + p {
    margin-top: 0.85rem;
  }
  & ul {
    padding-left: 1.2rem;
    list-style-position: outside;
  }
  & li + li {
    margin-top: 0.5rem;
  }
  & h3 {
    font-size: 1.125rem;
    margin: 1.25rem 0 0.5rem;
  }
  & h3:first-child {
    margin-top: 0;
  }
  & .entries {
    display: flex;
    flex-direction: column;
  }
  & .entries a {
    font-size: 1rem;
    text-decoration: none;
    padding: 0.35rem 0;
    border-bottom: 1px solid var(--content-panel-border);
  }
  & .entries a:last-child {
    border-bottom: 0;
  }
  & .entries a:hover {
    text-decoration: underline;
  }
}
