  </div>
  
  </main>
  <footer>
    <div class="left-column"></div>
    <div class="center-column"></div>
    <div class="right-column">
      <div>Website maintained by <@ emit(siteAuthor); @>.</div>
      <div>Last modified on <@ emit(dayOfMonth()); @> <@ emit(monthName()); @> <@ emit(year()); @>.</div>
    </div>
  </footer>
  </body>
</html>
