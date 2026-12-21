@media not print {
  :root {
    --black: rgb(3,3,3);
    --white: rgb(252,252,252);
    --blue: #0044CC;
    --bright-blue : #85ADFF;
  }
}
@media print {
  :root {
    --black: black;
    --white: white;
    --blue: #0044CC;
    --bright-blue : #85ADFF;
  }
}

<@ include("./fonts-1.i"); @>

/* Theme #1
 * For themting, we use "scoped CSS variables".
 */
html.my-theme-1 {
  --header-link-color: var(--bright-blue);
  --header-text-color: var(--white);
  --header-background-color: var(--black);

  --main-link-color: var(--blue);
  --main-text-color: var(--black);
  --main-background-color: var(--white);

  --footer-link-color: var(--bright-blue);
  --footer-text-color: var(--white);
  --footer-background-color: var(--black);

  --html-link-color: var(--blue);
  --html-text-color: var(--black);
  --html-background-color: var(--white);
}

:root {
  --h1-margin: 0.67em 0;
  --h1-font-size: 2.5rem !important;

  --h2-margin: 0.75em 0;
  --h2-font-size: 2rem !important;

  --h3-margin: 0.83em 0;
  --h3-font-size: 1.75rem !important;

  --h4-margin: 1.12em 0;
  --h4-font-size: 1.5rem !important;

  --h5-margin: 1.50em 0;
  --h5-font-size: 1.25rem !important;

  --h6-margin: 1.67em 0;
  --h6-font-size: 1rem !important;

  --font-family-default: 'my-sans';
  --font-family-code: 'my-code';
  --font-family-sans: 'my-sans';

  /* The default font size. */
  --default-font-size: 0.875rem;

  /* Shared light content panels and keyboard focus. */
  --content-panel-surface: #f5f7f8;
  --content-panel-border: #ccd4da;
  --content-panel-focus: #875100;
}

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

html.my-theme-1 {
  font-family: var(--font-family-default);
}

html.my-theme-1 code {
  font-family: var(--font-family-code);
  font-size: var(--default-font-size);
}

html.my-theme-1 pre {
  background-color: rgb(240,240,240);
  padding: 1rem;
  overflow-x: auto;
}
