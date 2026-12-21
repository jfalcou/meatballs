<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="class">
    <name>mbs::band_view</name>
    <filename>classmbs_1_1band__view.html</filename>
    <templarg>real T</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>band_view</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a63a9c953d9de440664de454490747327</anchor>
      <arglist>(T *origin, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t kl, std::ptrdiff_t ku, std::ptrdiff_t step0, std::ptrdiff_t step1) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>cols</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a2b63019e662742c2df8bc66a8eeb7290</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>lower_bandwidth</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a3fdedeab041c6c7fbd7888b70602fd11</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr T &amp;</type>
      <name>operator()</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a8dfa179d974722a1adb534fe709baf76</anchor>
      <arglist>(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr T *</type>
      <name>origin</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a08ebb684da1909d026a02a6042bc87ca</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>rows</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a7a99a939465d59ace373f793a2b15961</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>step</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a9abad94a5a303c5af83a60cbf74eed45</anchor>
      <arglist>(int d) const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>upper_bandwidth</name>
      <anchorfile>classmbs_1_1band__view.html</anchorfile>
      <anchor>a2d3e98283fd6350b3c20755b4ce0da2c</anchor>
      <arglist>() const noexcept</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>mbs::matrix_view</name>
    <filename>classmbs_1_1matrix__view.html</filename>
    <templarg>real T</templarg>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>cols</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>a0b40207f3f3c9cfa4d1bc555f548347c</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr T *</type>
      <name>data</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>a68c8a2b7977a83f89d5e293895484a63</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>matrix_view</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>a8030493e33b1b42c87b97a605bc30647</anchor>
      <arglist>(T *data, std::ptrdiff_t rows, std::ptrdiff_t cols, layout order)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>matrix_view</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>a7fc312cc5a9a9efacb4770342259673d</anchor>
      <arglist>(T *data, std::ptrdiff_t rows, std::ptrdiff_t cols, layout order, std::ptrdiff_t ld)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>matrix_view</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>aecc18250c7fcbd3f3193088eaa665da2</anchor>
      <arglist>(T *data, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t stride0, std::ptrdiff_t stride1)</arglist>
    </member>
    <member kind="function">
      <type>constexpr T &amp;</type>
      <name>operator()</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>adf42b3efb5322202f8b976f57f79ca7b</anchor>
      <arglist>(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>rows</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>af47138fdc44a3cf1ab8216843858b620</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>stride</name>
      <anchorfile>classmbs_1_1matrix__view.html</anchorfile>
      <anchor>addb2c046dc540236e5adb46108dc2442</anchor>
      <arglist>(int d) const noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>mbs::config::overrides</name>
    <filename>structmbs_1_1config_1_1overrides.html</filename>
  </compound>
  <compound kind="class">
    <name>mbs::packed_view</name>
    <filename>classmbs_1_1packed__view.html</filename>
    <templarg>real T</templarg>
    <member kind="function">
      <type>constexpr T *</type>
      <name>data</name>
      <anchorfile>classmbs_1_1packed__view.html</anchorfile>
      <anchor>acacb203e52b45e4b761610682665c6cb</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr layout</type>
      <name>order</name>
      <anchorfile>classmbs_1_1packed__view.html</anchorfile>
      <anchor>acb8f3215e49580d23c63ad0b85add619</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>packed_view</name>
      <anchorfile>classmbs_1_1packed__view.html</anchorfile>
      <anchor>a63d478ce3654fa12bb316e01e7f19769</anchor>
      <arglist>(T *data, std::ptrdiff_t n, layout order=layout::col_major) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>size</name>
      <anchorfile>classmbs_1_1packed__view.html</anchorfile>
      <anchor>adb88c541432aaaf8bb3940d61450da58</anchor>
      <arglist>() const noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>mbs::triangle</name>
    <filename>structmbs_1_1triangle.html</filename>
    <templarg>typename Storage</templarg>
    <templarg>uplo Part</templarg>
    <templarg>diagonal Diag</templarg>
  </compound>
  <compound kind="class">
    <name>mbs::vector_view</name>
    <filename>classmbs_1_1vector__view.html</filename>
    <templarg>real T</templarg>
    <member kind="function">
      <type>constexpr T *</type>
      <name>data</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>a803f955a9430ae856d9b69fe221cfdf8</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr T &amp;</type>
      <name>operator[]</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>a9156ffbfeaaa305aed7e590070808bc6</anchor>
      <arglist>(std::ptrdiff_t i) const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>size</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>a89698b171283cf6673d78bcb88aa071b</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>stride</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>a18b5683d1cdcc8693cb01a39771dd49d</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>vector_view</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>a2aec9d70c3ade8463ee24d0354902b7f</anchor>
      <arglist>(T *data, std::ptrdiff_t size, std::ptrdiff_t stride=1)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>vector_view</name>
      <anchorfile>classmbs_1_1vector__view.html</anchorfile>
      <anchor>af97f8621b95979c29bdd5951475b87a6</anchor>
      <arglist>(vector_view&lt; U &gt; v) noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>mbs::view_traits</name>
    <filename>structmbs_1_1view__traits.html</filename>
    <templarg>typename V</templarg>
  </compound>
  <compound kind="concept">
    <name>mbs::real</name>
    <filename>conceptmbs_1_1real.html</filename>
  </compound>
  <compound kind="concept">
    <name>mbs::strided_matrix</name>
    <filename>conceptmbs_1_1strided__matrix.html</filename>
  </compound>
  <compound kind="concept">
    <name>mbs::strided_vector</name>
    <filename>conceptmbs_1_1strided__vector.html</filename>
  </compound>
  <compound kind="concept">
    <name>mbs::writable_matrix</name>
    <filename>conceptmbs_1_1writable__matrix.html</filename>
  </compound>
  <compound kind="concept">
    <name>mbs::writable_vector</name>
    <filename>conceptmbs_1_1writable__vector.html</filename>
  </compound>
  <compound kind="namespace">
    <name>mbs</name>
    <filename>namespacembs.html</filename>
    <namespace>mbs::config</namespace>
    <class kind="class">mbs::band_view</class>
    <class kind="class">mbs::matrix_view</class>
    <class kind="class">mbs::packed_view</class>
    <class kind="struct">mbs::triangle</class>
    <class kind="class">mbs::vector_view</class>
    <class kind="struct">mbs::view_traits</class>
    <concept>mbs::real</concept>
    <concept>mbs::strided_matrix</concept>
    <concept>mbs::strided_vector</concept>
    <concept>mbs::writable_matrix</concept>
    <concept>mbs::writable_vector</concept>
    <member kind="typedef">
      <type>typename view_traits&lt; std::remove_cvref_t&lt; V &gt; &gt;::value_type</type>
      <name>element_t</name>
      <anchorfile>group__meatballs__element__t.html</anchorfile>
      <anchor>ga10f03f413610d978d1f96aea9f3a7af1</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>std::remove_const_t&lt; element_t&lt; V &gt; &gt;</type>
      <name>value_t</name>
      <anchorfile>group__meatballs__value__t.html</anchorfile>
      <anchor>gacdb7a262d090a44dbc78831423a9c434</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>diagonal</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga81581df1f9c58fa9a0d92716f092bf71</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>layout</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga8b0950f88f276caf8b22c223c4f7f822</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>uplo</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga4729b8948413ada1ddba228fc07e4789</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga4729b8948413ada1ddba228fc07e4789a81e073b428b50247daba38531dcf412a">lower</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga4729b8948413ada1ddba228fc07e4789a0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>as_matrix</name>
      <anchorfile>group__meatballs__as__matrix.html</anchorfile>
      <anchor>ga45761b7d1c91abdb20a4e14285e7d946</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>as_vector</name>
      <anchorfile>group__meatballs__as__vector.html</anchorfile>
      <anchor>gabf2013d03dc76732509ba9597a271b77</anchor>
      <arglist>(V const &amp;v) noexcept</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>asum</name>
      <anchorfile>group__meatballs__asum.html</anchorfile>
      <anchor>ga2d614cad1e6415bdd871c74074ebcaea</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>axpy</name>
      <anchorfile>group__meatballs__axpy.html</anchorfile>
      <anchor>ga2cb066cf575e752534d93b55167339b2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>band</name>
      <anchorfile>group__meatballs__band.html</anchorfile>
      <anchor>ga6365b9e7f043c13b3a63a06e39fa4930</anchor>
      <arglist>(M const &amp;storage, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t kl, std::ptrdiff_t ku)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>copy</name>
      <anchorfile>group__meatballs__copy.html</anchorfile>
      <anchor>ga3239f95306a900a457e9a8531cc54a42</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>data</name>
      <anchorfile>group__meatballs__data.html</anchorfile>
      <anchor>gac495ec5d77f9875f180115b904029139</anchor>
      <arglist>(V const &amp;v)</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>dot</name>
      <anchorfile>group__meatballs__dot.html</anchorfile>
      <anchor>ga4663d58fa296f9985e3398627ca045f6</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dsdot</name>
      <anchorfile>group__meatballs__dsdot.html</anchorfile>
      <anchor>gab27a6f7330339afe49ae22abf8348303</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gbmv</name>
      <anchorfile>group__meatballs__gbmv.html</anchorfile>
      <anchor>gae7b3dd2c1031fad8344c0308140a5195</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, band_view&lt; S &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gemm</name>
      <anchorfile>group__meatballs__gemm.html</anchorfile>
      <anchor>ga859b016b3bc545336133b57bf9e52c80</anchor>
      <arglist>(value_t&lt; C &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gemv</name>
      <anchorfile>group__meatballs__gemv.html</anchorfile>
      <anchor>ga5a228d28fd7fde79eb0e20536480093c</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, M const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ger</name>
      <anchorfile>group__meatballs__ger.html</anchorfile>
      <anchor>ga8160c036a2e048e2bd9425e26ab8b030</anchor>
      <arglist>(value_t&lt; M &gt; alpha, X const &amp;x, Y const &amp;y, M const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>std::ptrdiff_t</type>
      <name>iamax</name>
      <anchorfile>group__meatballs__iamax.html</anchorfile>
      <anchor>gaec6f420392bec52f9fba74ca055a779a</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>lower</name>
      <anchorfile>group__meatballs__lower.html</anchorfile>
      <anchor>ga7758467448cdb32ed5512dccd00b2136</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>nrm2</name>
      <anchorfile>group__meatballs__nrm2.html</anchorfile>
      <anchor>ga862079d5a6e810514d212427af2212ef</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>packed</name>
      <anchorfile>group__meatballs__packed.html</anchorfile>
      <anchor>ga0db10bf60d1d6369106ef40fd3adf289</anchor>
      <arglist>(T *data, std::ptrdiff_t n, layout order=layout::col_major)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rot</name>
      <anchorfile>group__meatballs__rot.html</anchorfile>
      <anchor>ga31848e819d19fb23ce731c32224f8457</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, value_t&lt; X &gt; c, value_t&lt; X &gt; s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotg</name>
      <anchorfile>group__meatballs__rotg.html</anchorfile>
      <anchor>ga244c43ecf86cbb7463c21306f5429c61</anchor>
      <arglist>(T &amp;a, T &amp;b, T &amp;c, T &amp;s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotm</name>
      <anchorfile>group__meatballs__rotm.html</anchorfile>
      <anchor>ga8c5282695c5fe712583ad618ab441325</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, std::span&lt; value_t&lt; X &gt; const, 5 &gt; param)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotmg</name>
      <anchorfile>group__meatballs__rotmg.html</anchorfile>
      <anchor>ga2961d09ea414a8f3301da82acc4b9c1b</anchor>
      <arglist>(T &amp;d1, T &amp;d2, T &amp;x1, T y1, std::span&lt; T, 5 &gt; param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sbmv</name>
      <anchorfile>group__meatballs__sbmv.html</anchorfile>
      <anchor>ga5195ecba90b3e1a8ce085d0a268aeaf2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>scal</name>
      <anchorfile>group__meatballs__scal.html</anchorfile>
      <anchor>ga3e690fe1c4d5982f0223591accbabeab</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>size</name>
      <anchorfile>group__meatballs__size.html</anchorfile>
      <anchor>ga796a61a86a63b0e0790bd081f6e9bb29</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spmv</name>
      <anchorfile>group__meatballs__spmv.html</anchorfile>
      <anchor>gaa29bee650cbd798373b1e2bc2011b99e</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spr</name>
      <anchorfile>group__meatballs__spr.html</anchorfile>
      <anchor>gafb151af2ef6f395e4e8551beca73b5b6</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spr2</name>
      <anchorfile>group__meatballs__spr2.html</anchorfile>
      <anchor>gad9c2b9fe4da525fb31beece7592e343a</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>stride</name>
      <anchorfile>group__meatballs__stride.html</anchorfile>
      <anchor>ga5ba58265ac6128d16393c8f4447e873c</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>group__meatballs__swap.html</anchorfile>
      <anchor>ga1da5d314bb2bf5772b5111fc51879b96</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>symm</name>
      <anchorfile>group__meatballs__symm.html</anchorfile>
      <anchor>ga09d715ad8c7b178e84939173c8819d98</anchor>
      <arglist>(value_t&lt; C &gt; alpha, triangle&lt; S, P &gt; const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>symv</name>
      <anchorfile>group__meatballs__symv.html</anchorfile>
      <anchor>ga923b91564fbe64186abb4d9b9eb4c49d</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr</name>
      <anchorfile>group__meatballs__syr.html</anchorfile>
      <anchor>ga250b5da8da6ddbd01e82e2a4024a49ed</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr2</name>
      <anchorfile>group__meatballs__syr2.html</anchorfile>
      <anchor>ga8aabfefed83a33143ebce3665e897207</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr2k</name>
      <anchorfile>group__meatballs__syr2k.html</anchorfile>
      <anchor>ga51c126818e626418bdf532da041ba4dd</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syrk</name>
      <anchorfile>group__meatballs__syrk.html</anchorfile>
      <anchor>gafe44a90e8b720218d9ff0e77dbb44529</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tbmv</name>
      <anchorfile>group__meatballs__tbmv.html</anchorfile>
      <anchor>ga22df8f120058c5bc4eaeb5b7fde57472</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tbsv</name>
      <anchorfile>group__meatballs__tbsv.html</anchorfile>
      <anchor>gabc5444639ee31cdcc2715ff732a9a8e1</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tpmv</name>
      <anchorfile>group__meatballs__tpmv.html</anchorfile>
      <anchor>ga31ade75bce4a6da4c7a4667f0c23d5c9</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tpsv</name>
      <anchorfile>group__meatballs__tpsv.html</anchorfile>
      <anchor>ga54557887860933953db8a5220dfe7971</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>transpose</name>
      <anchorfile>group__meatballs__transpose.html</anchorfile>
      <anchor>gacb1522874be28952e8b099a8f185d003</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trmm</name>
      <anchorfile>group__meatballs__trmm.html</anchorfile>
      <anchor>ga9bc0dd7228681cbb5e9f2cd6052e45a7</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trmv</name>
      <anchorfile>group__meatballs__trmv.html</anchorfile>
      <anchor>ga91b1c00d3ba7ca7c457a6bf2024d392d</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trsm</name>
      <anchorfile>group__meatballs__trsm.html</anchorfile>
      <anchor>ga30100c0c379bffc911e4bb8d32f5fcdd</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trsv</name>
      <anchorfile>group__meatballs__trsv.html</anchorfile>
      <anchor>ga17bd13454c75e4e649b1e3ae16dd06a5</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>unit_diagonal</name>
      <anchorfile>group__meatballs__unit__diagonal.html</anchorfile>
      <anchor>gae394ea9fae4a351684431e471ff10f85</anchor>
      <arglist>(triangle&lt; S, P &gt; const &amp;t) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>upper</name>
      <anchorfile>group__meatballs__upper.html</anchorfile>
      <anchor>gaaeef370c56c6bbe4566e3d7a9e9568ad</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
    <member kind="variable">
      <type>constexpr std::string_view</type>
      <name>version</name>
      <anchorfile>namespacembs.html</anchorfile>
      <anchor>aa12b8721ec196eba4d621b084f608957</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>mbs::config</name>
    <filename>namespacembs_1_1config.html</filename>
    <class kind="struct">mbs::config::overrides</class>
  </compound>
  <compound kind="group">
    <name>meatballs_level1</name>
    <title>BLAS level 1</title>
    <filename>group__meatballs__level1.html</filename>
    <subgroup>meatballs_asum</subgroup>
    <subgroup>meatballs_axpy</subgroup>
    <subgroup>meatballs_copy</subgroup>
    <subgroup>meatballs_dot</subgroup>
    <subgroup>meatballs_dsdot</subgroup>
    <subgroup>meatballs_iamax</subgroup>
    <subgroup>meatballs_nrm2</subgroup>
    <subgroup>meatballs_rot</subgroup>
    <subgroup>meatballs_rotg</subgroup>
    <subgroup>meatballs_rotm</subgroup>
    <subgroup>meatballs_rotmg</subgroup>
    <subgroup>meatballs_scal</subgroup>
    <subgroup>meatballs_swap</subgroup>
  </compound>
  <compound kind="group">
    <name>meatballs_level2</name>
    <title>BLAS level 2</title>
    <filename>group__meatballs__level2.html</filename>
    <subgroup>meatballs_gbmv</subgroup>
    <subgroup>meatballs_gemv</subgroup>
    <subgroup>meatballs_ger</subgroup>
    <subgroup>meatballs_sbmv</subgroup>
    <subgroup>meatballs_spmv</subgroup>
    <subgroup>meatballs_spr</subgroup>
    <subgroup>meatballs_spr2</subgroup>
    <subgroup>meatballs_symv</subgroup>
    <subgroup>meatballs_syr</subgroup>
    <subgroup>meatballs_syr2</subgroup>
    <subgroup>meatballs_tbmv</subgroup>
    <subgroup>meatballs_tbsv</subgroup>
    <subgroup>meatballs_tpmv</subgroup>
    <subgroup>meatballs_tpsv</subgroup>
    <subgroup>meatballs_trmv</subgroup>
    <subgroup>meatballs_trsv</subgroup>
  </compound>
  <compound kind="group">
    <name>meatballs_level3</name>
    <title>BLAS level 3</title>
    <filename>group__meatballs__level3.html</filename>
    <subgroup>meatballs_gemm</subgroup>
    <subgroup>meatballs_symm</subgroup>
    <subgroup>meatballs_syr2k</subgroup>
    <subgroup>meatballs_syrk</subgroup>
    <subgroup>meatballs_trmm</subgroup>
    <subgroup>meatballs_trsm</subgroup>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas</name>
    <title>CBLAS interface</title>
    <filename>group__meatballs__cblas.html</filename>
    <subgroup>meatballs_cblas_dsdot</subgroup>
    <subgroup>meatballs_cblas_iamax</subgroup>
    <subgroup>meatballs_cblas_asum</subgroup>
    <subgroup>meatballs_cblas_axpy</subgroup>
    <subgroup>meatballs_cblas_copy</subgroup>
    <subgroup>meatballs_cblas_dot</subgroup>
    <subgroup>meatballs_cblas_gbmv</subgroup>
    <subgroup>meatballs_cblas_gemm</subgroup>
    <subgroup>meatballs_cblas_gemv</subgroup>
    <subgroup>meatballs_cblas_ger</subgroup>
    <subgroup>meatballs_cblas_nrm2</subgroup>
    <subgroup>meatballs_cblas_rot</subgroup>
    <subgroup>meatballs_cblas_rotg</subgroup>
    <subgroup>meatballs_cblas_rotm</subgroup>
    <subgroup>meatballs_cblas_rotmg</subgroup>
    <subgroup>meatballs_cblas_sbmv</subgroup>
    <subgroup>meatballs_cblas_scal</subgroup>
    <subgroup>meatballs_cblas_spmv</subgroup>
    <subgroup>meatballs_cblas_spr</subgroup>
    <subgroup>meatballs_cblas_spr2</subgroup>
    <subgroup>meatballs_cblas_swap</subgroup>
    <subgroup>meatballs_cblas_symm</subgroup>
    <subgroup>meatballs_cblas_symv</subgroup>
    <subgroup>meatballs_cblas_syr</subgroup>
    <subgroup>meatballs_cblas_syr2</subgroup>
    <subgroup>meatballs_cblas_syr2k</subgroup>
    <subgroup>meatballs_cblas_syrk</subgroup>
    <subgroup>meatballs_cblas_tbmv</subgroup>
    <subgroup>meatballs_cblas_tbsv</subgroup>
    <subgroup>meatballs_cblas_tpmv</subgroup>
    <subgroup>meatballs_cblas_tpsv</subgroup>
    <subgroup>meatballs_cblas_trmm</subgroup>
    <subgroup>meatballs_cblas_trmv</subgroup>
    <subgroup>meatballs_cblas_trsm</subgroup>
    <subgroup>meatballs_cblas_trsv</subgroup>
    <member kind="define">
      <type>#define</type>
      <name>CBLAS_INDEX</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga0cc6c9831e05958bc66dc000e02f33b9</anchor>
      <arglist></arglist>
    </member>
    <member kind="define">
      <type>#define</type>
      <name>CBLAS_INT</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gac28e6243e4c6cd0b876f1c60a7c228c1</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>enum CBLAS_DIAG</type>
      <name>CBLAS_DIAG</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga88abad0252d7707dcdbe67769702c5de</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>CBLAS_ORDER</type>
      <name>CBLAS_LAYOUT</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga1983d0d564aec34ab3f9b85b42306adb</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>enum CBLAS_ORDER</type>
      <name>CBLAS_ORDER</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gaf79872be0e6c939d848bf610aedb135f</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>enum CBLAS_SIDE</type>
      <name>CBLAS_SIDE</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gad7a3b5e9bd83242aab99ce8cc925ec4b</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>enum CBLAS_TRANSPOSE</type>
      <name>CBLAS_TRANSPOSE</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gad1f2c9f52a25be5e6dadd7e72e8c7c49</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>enum CBLAS_UPLO</type>
      <name>CBLAS_UPLO</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga21f77202746058553d70785e542ae1a6</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CBLAS_DIAG</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gaa03704b21f66a3d37d33a2cf65e2cbb3</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasNonUnit</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ggaa03704b21f66a3d37d33a2cf65e2cbb3a82bfd6c5bb4a1b1361fc5d661a6c7a38</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasUnit</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ggaa03704b21f66a3d37d33a2cf65e2cbb3a1fe5b22dd62df9d1b86e27b006b349a0</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CBLAS_ORDER</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga1716cd55ff3d4e9dfa8491a3c177c6fe</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasRowMajor</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga1716cd55ff3d4e9dfa8491a3c177c6feac02c7e388901d8d297241db643467721</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasColMajor</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga1716cd55ff3d4e9dfa8491a3c177c6fea36cca34e7a4808c97e4d234193dee127</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CBLAS_SIDE</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga4eba77400344ce7896faccf423c7fd5d</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasLeft</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga4eba77400344ce7896faccf423c7fd5daa40b040f8f2a954ad3f3b5f1b4573793</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasRight</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga4eba77400344ce7896faccf423c7fd5da69a5fc61edf60c56342e4baa15809c30</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CBLAS_TRANSPOSE</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga44dfaddb823648755b110dbad849c5a9</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasNoTrans</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga44dfaddb823648755b110dbad849c5a9a078792a66863859407a99ddb06312e79</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasTrans</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga44dfaddb823648755b110dbad849c5a9a267e1fb6eb583ddefd2923d95a944ec8</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasConjTrans</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga44dfaddb823648755b110dbad849c5a9a9f6c122ea555e68fef871c94bd58342f</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CBLAS_UPLO</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>ga1e6fa56583dce4a18e619688ff08892f</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasUpper</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga1e6fa56583dce4a18e619688ff08892faca9d16a7c20129fcb9b5a9c8ab90b813</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumvalue">
      <name>CblasLower</name>
      <anchorfile>group__meatballs__cblas.html</anchorfile>
      <anchor>gga1e6fa56583dce4a18e619688ff08892fa68d86f377636767065ef016b13801c47</anchor>
      <arglist></arglist>
    </member>
    <docanchor file="group__meatballs__cblas.html" title="Argument checks">meatballs_cblas_checks</docanchor>
  </compound>
  <compound kind="group">
    <name>meatballs_configuration</name>
    <title>Configuration</title>
    <filename>group__meatballs__configuration.html</filename>
    <subgroup>meatballs_assert</subgroup>
    <subgroup>meatballs_assume</subgroup>
    <class kind="struct">mbs::config::overrides</class>
  </compound>
  <compound kind="group">
    <name>meatballs_assert</name>
    <title>MEATBALLS_ASSERT</title>
    <filename>group__meatballs__assert.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>MEATBALLS_ASSERT</name>
      <anchorfile>group__meatballs__assert.html</anchorfile>
      <anchor>ga6cd327944543973d0d000e7772d2c6c6</anchor>
      <arglist>(COND,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_assume</name>
    <title>MEATBALLS_ASSUME</title>
    <filename>group__meatballs__assume.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>MEATBALLS_ASSUME</name>
      <anchorfile>group__meatballs__assume.html</anchorfile>
      <anchor>gae91ede88ae2d4b22c7755fe1dd0d2a2f</anchor>
      <arglist>(COND,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_views</name>
    <title>Views and concepts</title>
    <filename>group__meatballs__views.html</filename>
    <subgroup>meatballs_as_matrix</subgroup>
    <subgroup>meatballs_as_vector</subgroup>
    <subgroup>meatballs_band</subgroup>
    <subgroup>meatballs_data</subgroup>
    <subgroup>meatballs_element_t</subgroup>
    <subgroup>meatballs_lower</subgroup>
    <subgroup>meatballs_packed</subgroup>
    <subgroup>meatballs_size</subgroup>
    <subgroup>meatballs_stride</subgroup>
    <subgroup>meatballs_transpose</subgroup>
    <subgroup>meatballs_unit_diagonal</subgroup>
    <subgroup>meatballs_upper</subgroup>
    <subgroup>meatballs_value_t</subgroup>
    <class kind="class">mbs::band_view</class>
    <class kind="class">mbs::matrix_view</class>
    <class kind="class">mbs::packed_view</class>
    <class kind="struct">mbs::triangle</class>
    <class kind="class">mbs::vector_view</class>
    <class kind="struct">mbs::view_traits</class>
    <concept>mbs::real</concept>
    <concept>mbs::strided_matrix</concept>
    <concept>mbs::strided_vector</concept>
    <concept>mbs::writable_matrix</concept>
    <concept>mbs::writable_vector</concept>
    <member kind="enumeration">
      <type></type>
      <name>mbs::diagonal</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga81581df1f9c58fa9a0d92716f092bf71</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::layout</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga8b0950f88f276caf8b22c223c4f7f822</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::uplo</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga4729b8948413ada1ddba228fc07e4789</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views.html" anchor="gga4729b8948413ada1ddba228fc07e4789a81e073b428b50247daba38531dcf412a">lower</enumvalue>
      <enumvalue file="group__meatballs__views.html" anchor="gga4729b8948413ada1ddba228fc07e4789a0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_dsdot</name>
    <title>cblas_dsdot</title>
    <filename>group__meatballs__cblas__dsdot.html</filename>
    <member kind="function">
      <type>double</type>
      <name>cblas_dsdot</name>
      <anchorfile>group__meatballs__cblas__dsdot.html</anchorfile>
      <anchor>ga9ba757e7146ac7bbbed109d72b10fa94</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx, float const *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_iamax</name>
    <title>cblas_isamax, cblas_idamax</title>
    <filename>group__meatballs__cblas__iamax.html</filename>
    <member kind="function">
      <type>CBLAS_INDEX</type>
      <name>cblas_isamax</name>
      <anchorfile>group__meatballs__cblas__iamax.html</anchorfile>
      <anchor>gab88aa203e4a6dd79d98ecbfc76b19a20</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>CBLAS_INDEX</type>
      <name>cblas_idamax</name>
      <anchorfile>group__meatballs__cblas__iamax.html</anchorfile>
      <anchor>ga37f10604c5bda18e362632aa35239362</anchor>
      <arglist>(CBLAS_INT n, double const *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_asum</name>
    <title>cblas_sasum, cblas_dasum</title>
    <filename>group__meatballs__cblas__asum.html</filename>
    <member kind="function">
      <type>float</type>
      <name>cblas_sasum</name>
      <anchorfile>group__meatballs__cblas__asum.html</anchorfile>
      <anchor>gaf72a6fe0e5fec55369753fc633d2cd37</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>cblas_dasum</name>
      <anchorfile>group__meatballs__cblas__asum.html</anchorfile>
      <anchor>ga93956ca1db4782f0f64d2512e9b17550</anchor>
      <arglist>(CBLAS_INT n, double const *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_axpy</name>
    <title>cblas_saxpy, cblas_daxpy</title>
    <filename>group__meatballs__cblas__axpy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_saxpy</name>
      <anchorfile>group__meatballs__cblas__axpy.html</anchorfile>
      <anchor>ga0278672810161bdb428bb3f083a46fe9</anchor>
      <arglist>(CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_daxpy</name>
      <anchorfile>group__meatballs__cblas__axpy.html</anchorfile>
      <anchor>ga4cea30d20fe6b9451ef1f4a3d166f98d</anchor>
      <arglist>(CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_copy</name>
    <title>cblas_scopy, cblas_dcopy</title>
    <filename>group__meatballs__cblas__copy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_scopy</name>
      <anchorfile>group__meatballs__cblas__copy.html</anchorfile>
      <anchor>ga66d9ab410fbad611a4e501b12baf3175</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dcopy</name>
      <anchorfile>group__meatballs__cblas__copy.html</anchorfile>
      <anchor>ga5216667fe46fef175428159c08e137d5</anchor>
      <arglist>(CBLAS_INT n, double const *x, CBLAS_INT incx, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_dot</name>
    <title>cblas_sdot, cblas_ddot</title>
    <filename>group__meatballs__cblas__dot.html</filename>
    <member kind="function">
      <type>float</type>
      <name>cblas_sdot</name>
      <anchorfile>group__meatballs__cblas__dot.html</anchorfile>
      <anchor>ga022a9c911ae5881490f42bbba3d5c88f</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx, float const *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>cblas_ddot</name>
      <anchorfile>group__meatballs__cblas__dot.html</anchorfile>
      <anchor>gacb59d6539ac3a18af268d6c7e3570e27</anchor>
      <arglist>(CBLAS_INT n, double const *x, CBLAS_INT incx, double const *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gbmv</name>
    <title>cblas_sgbmv, cblas_dgbmv</title>
    <filename>group__meatballs__cblas__gbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv.html</anchorfile>
      <anchor>ga5ec4c0e23ba4666f8bed57d05467e7f5</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE trans, CBLAS_INT m, CBLAS_INT n, CBLAS_INT kl, CBLAS_INT ku, float alpha, float const *a, CBLAS_INT lda, float const *x, CBLAS_INT incx, float beta, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv.html</anchorfile>
      <anchor>gaa1db0881a9b1156720ab0cffc74efd03</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE trans, CBLAS_INT m, CBLAS_INT n, CBLAS_INT kl, CBLAS_INT ku, double alpha, double const *a, CBLAS_INT lda, double const *x, CBLAS_INT incx, double beta, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gemm</name>
    <title>cblas_sgemm, cblas_dgemm</title>
    <filename>group__meatballs__cblas__gemm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sgemm</name>
      <anchorfile>group__meatballs__cblas__gemm.html</anchorfile>
      <anchor>gaf32ecd31cae73271fa2fe4f540947996</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE transa, CBLAS_TRANSPOSE transb, CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, float alpha, float const *a, CBLAS_INT lda, float const *b, CBLAS_INT ldb, float beta, float *c, CBLAS_INT ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dgemm</name>
      <anchorfile>group__meatballs__cblas__gemm.html</anchorfile>
      <anchor>ga8e3d2d0ad9974b7c18ad6577caddf632</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE transa, CBLAS_TRANSPOSE transb, CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, double alpha, double const *a, CBLAS_INT lda, double const *b, CBLAS_INT ldb, double beta, double *c, CBLAS_INT ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gemv</name>
    <title>cblas_sgemv, cblas_dgemv</title>
    <filename>group__meatballs__cblas__gemv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sgemv</name>
      <anchorfile>group__meatballs__cblas__gemv.html</anchorfile>
      <anchor>gab52cf463ec68563a1f34bfb910fd8626</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE trans, CBLAS_INT m, CBLAS_INT n, float alpha, float const *a, CBLAS_INT lda, float const *x, CBLAS_INT incx, float beta, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dgemv</name>
      <anchorfile>group__meatballs__cblas__gemv.html</anchorfile>
      <anchor>ga2563fef3cf96c0e2d4ee45a0330ef03c</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_TRANSPOSE trans, CBLAS_INT m, CBLAS_INT n, double alpha, double const *a, CBLAS_INT lda, double const *x, CBLAS_INT incx, double beta, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_ger</name>
    <title>cblas_sger, cblas_dger</title>
    <filename>group__meatballs__cblas__ger.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sger</name>
      <anchorfile>group__meatballs__cblas__ger.html</anchorfile>
      <anchor>gaf9f383383c0084fe3ca6068313fca12e</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_INT m, CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float const *y, CBLAS_INT incy, float *a, CBLAS_INT lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dger</name>
      <anchorfile>group__meatballs__cblas__ger.html</anchorfile>
      <anchor>ga95af386c71d1ed03657ad93321aad5d6</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_INT m, CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double const *y, CBLAS_INT incy, double *a, CBLAS_INT lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_nrm2</name>
    <title>cblas_snrm2, cblas_dnrm2</title>
    <filename>group__meatballs__cblas__nrm2.html</filename>
    <member kind="function">
      <type>float</type>
      <name>cblas_snrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2.html</anchorfile>
      <anchor>ga57c41c41b0b47529419ce6cc62dcc986</anchor>
      <arglist>(CBLAS_INT n, float const *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>cblas_dnrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2.html</anchorfile>
      <anchor>ga65923b760a37e9351950ed994a73c7d7</anchor>
      <arglist>(CBLAS_INT n, double const *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rot</name>
    <title>cblas_srot, cblas_drot</title>
    <filename>group__meatballs__cblas__rot.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_srot</name>
      <anchorfile>group__meatballs__cblas__rot.html</anchorfile>
      <anchor>gad0c4c2dcff273b5dee4d1628d767789a</anchor>
      <arglist>(CBLAS_INT n, float *x, CBLAS_INT incx, float *y, CBLAS_INT incy, float c, float s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_drot</name>
      <anchorfile>group__meatballs__cblas__rot.html</anchorfile>
      <anchor>ga80a89f73ff61aa9d11e08e58f4dc46f9</anchor>
      <arglist>(CBLAS_INT n, double *x, CBLAS_INT incx, double *y, CBLAS_INT incy, double c, double s)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotg</name>
    <title>cblas_srotg, cblas_drotg</title>
    <filename>group__meatballs__cblas__rotg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_srotg</name>
      <anchorfile>group__meatballs__cblas__rotg.html</anchorfile>
      <anchor>gaa9c8e8c02791bc4c1ea56d509bff5c82</anchor>
      <arglist>(float *a, float *b, float *c, float *s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_drotg</name>
      <anchorfile>group__meatballs__cblas__rotg.html</anchorfile>
      <anchor>gae9c72609641108287193098b5e3016fb</anchor>
      <arglist>(double *a, double *b, double *c, double *s)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotm</name>
    <title>cblas_srotm, cblas_drotm</title>
    <filename>group__meatballs__cblas__rotm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_srotm</name>
      <anchorfile>group__meatballs__cblas__rotm.html</anchorfile>
      <anchor>ga21a3e18276ad54b3abbc6f661fc03521</anchor>
      <arglist>(CBLAS_INT n, float *x, CBLAS_INT incx, float *y, CBLAS_INT incy, float const *param)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_drotm</name>
      <anchorfile>group__meatballs__cblas__rotm.html</anchorfile>
      <anchor>ga3630cf64f2b2267c86a671225e8d26e6</anchor>
      <arglist>(CBLAS_INT n, double *x, CBLAS_INT incx, double *y, CBLAS_INT incy, double const *param)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotmg</name>
    <title>cblas_srotmg, cblas_drotmg</title>
    <filename>group__meatballs__cblas__rotmg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_srotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg.html</anchorfile>
      <anchor>gafddaf38cb34ade099c82894b91bf114f</anchor>
      <arglist>(float *d1, float *d2, float *x1, float y1, float *param)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_drotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg.html</anchorfile>
      <anchor>ga68175494819bef93e85d14dabb73a0e0</anchor>
      <arglist>(double *d1, double *d2, double *x1, double y1, double *param)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_sbmv</name>
    <title>cblas_ssbmv, cblas_dsbmv</title>
    <filename>group__meatballs__cblas__sbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv.html</anchorfile>
      <anchor>ga57914c7d8697dfe59907938a522dbfdf</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, CBLAS_INT k, float alpha, float const *a, CBLAS_INT lda, float const *x, CBLAS_INT incx, float beta, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv.html</anchorfile>
      <anchor>ga0b99846eee682e60d32e28233ddb1cd1</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, CBLAS_INT k, double alpha, double const *a, CBLAS_INT lda, double const *x, CBLAS_INT incx, double beta, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_scal</name>
    <title>cblas_sscal, cblas_dscal</title>
    <filename>group__meatballs__cblas__scal.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sscal</name>
      <anchorfile>group__meatballs__cblas__scal.html</anchorfile>
      <anchor>gaa041c7e41e4f460907c6089518c26a71</anchor>
      <arglist>(CBLAS_INT n, float alpha, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dscal</name>
      <anchorfile>group__meatballs__cblas__scal.html</anchorfile>
      <anchor>gabefa7c4c0e8daaca4b56de5c7c20b45d</anchor>
      <arglist>(CBLAS_INT n, double alpha, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spmv</name>
    <title>cblas_sspmv, cblas_dspmv</title>
    <filename>group__meatballs__cblas__spmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sspmv</name>
      <anchorfile>group__meatballs__cblas__spmv.html</anchorfile>
      <anchor>gad6d04ff95f9341e593ad965bc87554e2</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *ap, float const *x, CBLAS_INT incx, float beta, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dspmv</name>
      <anchorfile>group__meatballs__cblas__spmv.html</anchorfile>
      <anchor>ga76dd530d7c2b45ac5cb1a1bab24d3697</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *ap, double const *x, CBLAS_INT incx, double beta, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spr</name>
    <title>cblas_sspr, cblas_dspr</title>
    <filename>group__meatballs__cblas__spr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sspr</name>
      <anchorfile>group__meatballs__cblas__spr.html</anchorfile>
      <anchor>ga8efed13286e2a4b9ccaca1145c300eee</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dspr</name>
      <anchorfile>group__meatballs__cblas__spr.html</anchorfile>
      <anchor>ga2a2668e34733f21fa85ab47fadbc334c</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double *ap)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spr2</name>
    <title>cblas_sspr2, cblas_dspr2</title>
    <filename>group__meatballs__cblas__spr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sspr2</name>
      <anchorfile>group__meatballs__cblas__spr2.html</anchorfile>
      <anchor>gac70feaca5ca2781446abe165a28afed2</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float const *y, CBLAS_INT incy, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dspr2</name>
      <anchorfile>group__meatballs__cblas__spr2.html</anchorfile>
      <anchor>ga8566420d24ad978bd2bb97941fbb7422</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double const *y, CBLAS_INT incy, double *ap)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_swap</name>
    <title>cblas_sswap, cblas_dswap</title>
    <filename>group__meatballs__cblas__swap.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_sswap</name>
      <anchorfile>group__meatballs__cblas__swap.html</anchorfile>
      <anchor>ga91b2a5b517240817f9b1c3bbfcc6ee21</anchor>
      <arglist>(CBLAS_INT n, float *x, CBLAS_INT incx, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dswap</name>
      <anchorfile>group__meatballs__cblas__swap.html</anchorfile>
      <anchor>ga75cde51732dbb10960977caaf1b43fd0</anchor>
      <arglist>(CBLAS_INT n, double *x, CBLAS_INT incx, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_symm</name>
    <title>cblas_ssymm, cblas_dsymm</title>
    <filename>group__meatballs__cblas__symm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssymm</name>
      <anchorfile>group__meatballs__cblas__symm.html</anchorfile>
      <anchor>gaccc99750bd2e68ec64bc7a62dd7e9497</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_INT m, CBLAS_INT n, float alpha, float const *a, CBLAS_INT lda, float const *b, CBLAS_INT ldb, float beta, float *c, CBLAS_INT ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsymm</name>
      <anchorfile>group__meatballs__cblas__symm.html</anchorfile>
      <anchor>ga79419f6873e7d336cde043bc4726e413</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_INT m, CBLAS_INT n, double alpha, double const *a, CBLAS_INT lda, double const *b, CBLAS_INT ldb, double beta, double *c, CBLAS_INT ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_symv</name>
    <title>cblas_ssymv, cblas_dsymv</title>
    <filename>group__meatballs__cblas__symv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssymv</name>
      <anchorfile>group__meatballs__cblas__symv.html</anchorfile>
      <anchor>gaf844ff4ac9e42efeec32aa6d8a07823a</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *a, CBLAS_INT lda, float const *x, CBLAS_INT incx, float beta, float *y, CBLAS_INT incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsymv</name>
      <anchorfile>group__meatballs__cblas__symv.html</anchorfile>
      <anchor>gad702765ff377966c8c5ddfa5415c2f3f</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *a, CBLAS_INT lda, double const *x, CBLAS_INT incx, double beta, double *y, CBLAS_INT incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr</name>
    <title>cblas_ssyr, cblas_dsyr</title>
    <filename>group__meatballs__cblas__syr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssyr</name>
      <anchorfile>group__meatballs__cblas__syr.html</anchorfile>
      <anchor>ga0bbed0d7a5b4b9b7a1cdae0bad6c4da6</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float *a, CBLAS_INT lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsyr</name>
      <anchorfile>group__meatballs__cblas__syr.html</anchorfile>
      <anchor>ga7d0d85c2e609ed56f590c7ec4d8413e4</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double *a, CBLAS_INT lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr2</name>
    <title>cblas_ssyr2, cblas_dsyr2</title>
    <filename>group__meatballs__cblas__syr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssyr2</name>
      <anchorfile>group__meatballs__cblas__syr2.html</anchorfile>
      <anchor>ga4c5122ad9af32c575ca3f95149610d77</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, float alpha, float const *x, CBLAS_INT incx, float const *y, CBLAS_INT incy, float *a, CBLAS_INT lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsyr2</name>
      <anchorfile>group__meatballs__cblas__syr2.html</anchorfile>
      <anchor>ga618e84f452bbf24da2e972e7b8fe8ca1</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_INT n, double alpha, double const *x, CBLAS_INT incx, double const *y, CBLAS_INT incy, double *a, CBLAS_INT lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr2k</name>
    <title>cblas_ssyr2k, cblas_dsyr2k</title>
    <filename>group__meatballs__cblas__syr2k.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k.html</anchorfile>
      <anchor>ga108c4f11338c6fd930151f267ba1d026</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_INT n, CBLAS_INT k, float alpha, float const *a, CBLAS_INT lda, float const *b, CBLAS_INT ldb, float beta, float *c, CBLAS_INT ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k.html</anchorfile>
      <anchor>gad0e43e248ee0af77ab60d95500acedcb</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_INT n, CBLAS_INT k, double alpha, double const *a, CBLAS_INT lda, double const *b, CBLAS_INT ldb, double beta, double *c, CBLAS_INT ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syrk</name>
    <title>cblas_ssyrk, cblas_dsyrk</title>
    <filename>group__meatballs__cblas__syrk.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_ssyrk</name>
      <anchorfile>group__meatballs__cblas__syrk.html</anchorfile>
      <anchor>gacd19dad5fd11f8c50e0f3a9223efbd36</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_INT n, CBLAS_INT k, float alpha, float const *a, CBLAS_INT lda, float beta, float *c, CBLAS_INT ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dsyrk</name>
      <anchorfile>group__meatballs__cblas__syrk.html</anchorfile>
      <anchor>gaab7f7e9a596d93681d2f13172495e0b1</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_INT n, CBLAS_INT k, double alpha, double const *a, CBLAS_INT lda, double beta, double *c, CBLAS_INT ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tbmv</name>
    <title>cblas_stbmv, cblas_dtbmv</title>
    <filename>group__meatballs__cblas__tbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_stbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv.html</anchorfile>
      <anchor>ga35baa58b14c9e08e54b3d1d7a9cdccf9</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, CBLAS_INT k, float const *a, CBLAS_INT lda, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv.html</anchorfile>
      <anchor>ga52a181009c90fe0609465ccee2fa0208</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, CBLAS_INT k, double const *a, CBLAS_INT lda, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tbsv</name>
    <title>cblas_stbsv, cblas_dtbsv</title>
    <filename>group__meatballs__cblas__tbsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_stbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv.html</anchorfile>
      <anchor>gaddc5ae153dc2b15fe4146750f4155271</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, CBLAS_INT k, float const *a, CBLAS_INT lda, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv.html</anchorfile>
      <anchor>gad7e53d9a1126a7da484df7ee3104e45a</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, CBLAS_INT k, double const *a, CBLAS_INT lda, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tpmv</name>
    <title>cblas_stpmv, cblas_dtpmv</title>
    <filename>group__meatballs__cblas__tpmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_stpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv.html</anchorfile>
      <anchor>ga574adf1f265581ac20234a4b50058ff7</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, float const *ap, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv.html</anchorfile>
      <anchor>gade4a22ff441d4d374cc1c8461939b140</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, double const *ap, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tpsv</name>
    <title>cblas_stpsv, cblas_dtpsv</title>
    <filename>group__meatballs__cblas__tpsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_stpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv.html</anchorfile>
      <anchor>ga9cf25068c7f41eb8e86b2d79efcd2da7</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, float const *ap, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv.html</anchorfile>
      <anchor>ga8169a7fdba0707ecce0554efaaca6519</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, double const *ap, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trmm</name>
    <title>cblas_strmm, cblas_dtrmm</title>
    <filename>group__meatballs__cblas__trmm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_strmm</name>
      <anchorfile>group__meatballs__cblas__trmm.html</anchorfile>
      <anchor>gab0b2d68645ae75ec2e8d212d5ab7a1c1</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT m, CBLAS_INT n, float alpha, float const *a, CBLAS_INT lda, float *b, CBLAS_INT ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtrmm</name>
      <anchorfile>group__meatballs__cblas__trmm.html</anchorfile>
      <anchor>ga6e407de42b067d9d6fe7acebd895efaf</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT m, CBLAS_INT n, double alpha, double const *a, CBLAS_INT lda, double *b, CBLAS_INT ldb)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trmv</name>
    <title>cblas_strmv, cblas_dtrmv</title>
    <filename>group__meatballs__cblas__trmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_strmv</name>
      <anchorfile>group__meatballs__cblas__trmv.html</anchorfile>
      <anchor>ga339e9cffb5d9645226d0667cf5997f93</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, float const *a, CBLAS_INT lda, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtrmv</name>
      <anchorfile>group__meatballs__cblas__trmv.html</anchorfile>
      <anchor>gab0d085ff12093eaafea21d556e9a5d75</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, double const *a, CBLAS_INT lda, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trsm</name>
    <title>cblas_strsm, cblas_dtrsm</title>
    <filename>group__meatballs__cblas__trsm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_strsm</name>
      <anchorfile>group__meatballs__cblas__trsm.html</anchorfile>
      <anchor>ga8bbb3b06b7cd5d19c3f8552016ba8226</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT m, CBLAS_INT n, float alpha, float const *a, CBLAS_INT lda, float *b, CBLAS_INT ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtrsm</name>
      <anchorfile>group__meatballs__cblas__trsm.html</anchorfile>
      <anchor>gaf11cd237c79e8149596b65f6b051f80d</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_SIDE side, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT m, CBLAS_INT n, double alpha, double const *a, CBLAS_INT lda, double *b, CBLAS_INT ldb)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trsv</name>
    <title>cblas_strsv, cblas_dtrsv</title>
    <filename>group__meatballs__cblas__trsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>cblas_strsv</name>
      <anchorfile>group__meatballs__cblas__trsv.html</anchorfile>
      <anchor>gaff1a3c83de789ae85d0e0172470ccaa1</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, float const *a, CBLAS_INT lda, float *x, CBLAS_INT incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>cblas_dtrsv</name>
      <anchorfile>group__meatballs__cblas__trsv.html</anchorfile>
      <anchor>ga32758143743980f6574d4adb0b317e42</anchor>
      <arglist>(CBLAS_ORDER layout, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans, CBLAS_DIAG diag, CBLAS_INT n, double const *a, CBLAS_INT lda, double *x, CBLAS_INT incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_as_matrix</name>
    <title>mbs::as_matrix</title>
    <filename>group__meatballs__as__matrix.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::as_matrix</name>
      <anchorfile>group__meatballs__as__matrix.html</anchorfile>
      <anchor>ga45761b7d1c91abdb20a4e14285e7d946</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_as_vector</name>
    <title>mbs::as_vector</title>
    <filename>group__meatballs__as__vector.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::as_vector</name>
      <anchorfile>group__meatballs__as__vector.html</anchorfile>
      <anchor>gabf2013d03dc76732509ba9597a271b77</anchor>
      <arglist>(V const &amp;v) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_asum</name>
    <title>mbs::asum</title>
    <filename>group__meatballs__asum.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::asum</name>
      <anchorfile>group__meatballs__asum.html</anchorfile>
      <anchor>ga2d614cad1e6415bdd871c74074ebcaea</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_axpy</name>
    <title>mbs::axpy</title>
    <filename>group__meatballs__axpy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::axpy</name>
      <anchorfile>group__meatballs__axpy.html</anchorfile>
      <anchor>ga2cb066cf575e752534d93b55167339b2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_band</name>
    <title>mbs::band</title>
    <filename>group__meatballs__band.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::band</name>
      <anchorfile>group__meatballs__band.html</anchorfile>
      <anchor>ga6365b9e7f043c13b3a63a06e39fa4930</anchor>
      <arglist>(M const &amp;storage, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t kl, std::ptrdiff_t ku)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_copy</name>
    <title>mbs::copy</title>
    <filename>group__meatballs__copy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::copy</name>
      <anchorfile>group__meatballs__copy.html</anchorfile>
      <anchor>ga3239f95306a900a457e9a8531cc54a42</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_data</name>
    <title>mbs::data</title>
    <filename>group__meatballs__data.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::data</name>
      <anchorfile>group__meatballs__data.html</anchorfile>
      <anchor>gac495ec5d77f9875f180115b904029139</anchor>
      <arglist>(V const &amp;v)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_dot</name>
    <title>mbs::dot</title>
    <filename>group__meatballs__dot.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::dot</name>
      <anchorfile>group__meatballs__dot.html</anchorfile>
      <anchor>ga4663d58fa296f9985e3398627ca045f6</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_dsdot</name>
    <title>mbs::dsdot</title>
    <filename>group__meatballs__dsdot.html</filename>
    <member kind="function">
      <type>double</type>
      <name>mbs::dsdot</name>
      <anchorfile>group__meatballs__dsdot.html</anchorfile>
      <anchor>gab27a6f7330339afe49ae22abf8348303</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_element_t</name>
    <title>mbs::element_t</title>
    <filename>group__meatballs__element__t.html</filename>
    <member kind="typedef">
      <type>typename view_traits&lt; std::remove_cvref_t&lt; V &gt; &gt;::value_type</type>
      <name>mbs::element_t</name>
      <anchorfile>group__meatballs__element__t.html</anchorfile>
      <anchor>ga10f03f413610d978d1f96aea9f3a7af1</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_gbmv</name>
    <title>mbs::gbmv</title>
    <filename>group__meatballs__gbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::gbmv</name>
      <anchorfile>group__meatballs__gbmv.html</anchorfile>
      <anchor>gae7b3dd2c1031fad8344c0308140a5195</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, band_view&lt; S &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_gemm</name>
    <title>mbs::gemm</title>
    <filename>group__meatballs__gemm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::gemm</name>
      <anchorfile>group__meatballs__gemm.html</anchorfile>
      <anchor>ga859b016b3bc545336133b57bf9e52c80</anchor>
      <arglist>(value_t&lt; C &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_gemv</name>
    <title>mbs::gemv</title>
    <filename>group__meatballs__gemv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::gemv</name>
      <anchorfile>group__meatballs__gemv.html</anchorfile>
      <anchor>ga5a228d28fd7fde79eb0e20536480093c</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, M const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_ger</name>
    <title>mbs::ger</title>
    <filename>group__meatballs__ger.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::ger</name>
      <anchorfile>group__meatballs__ger.html</anchorfile>
      <anchor>ga8160c036a2e048e2bd9425e26ab8b030</anchor>
      <arglist>(value_t&lt; M &gt; alpha, X const &amp;x, Y const &amp;y, M const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_iamax</name>
    <title>mbs::iamax</title>
    <filename>group__meatballs__iamax.html</filename>
    <member kind="function">
      <type>std::ptrdiff_t</type>
      <name>mbs::iamax</name>
      <anchorfile>group__meatballs__iamax.html</anchorfile>
      <anchor>gaec6f420392bec52f9fba74ca055a779a</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_lower</name>
    <title>mbs::lower</title>
    <filename>group__meatballs__lower.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::lower</name>
      <anchorfile>group__meatballs__lower.html</anchorfile>
      <anchor>ga7758467448cdb32ed5512dccd00b2136</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_nrm2</name>
    <title>mbs::nrm2</title>
    <filename>group__meatballs__nrm2.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::nrm2</name>
      <anchorfile>group__meatballs__nrm2.html</anchorfile>
      <anchor>ga862079d5a6e810514d212427af2212ef</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_packed</name>
    <title>mbs::packed</title>
    <filename>group__meatballs__packed.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::packed</name>
      <anchorfile>group__meatballs__packed.html</anchorfile>
      <anchor>ga0db10bf60d1d6369106ef40fd3adf289</anchor>
      <arglist>(T *data, std::ptrdiff_t n, layout order=layout::col_major)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_rot</name>
    <title>mbs::rot</title>
    <filename>group__meatballs__rot.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::rot</name>
      <anchorfile>group__meatballs__rot.html</anchorfile>
      <anchor>ga31848e819d19fb23ce731c32224f8457</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, value_t&lt; X &gt; c, value_t&lt; X &gt; s)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_rotg</name>
    <title>mbs::rotg</title>
    <filename>group__meatballs__rotg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::rotg</name>
      <anchorfile>group__meatballs__rotg.html</anchorfile>
      <anchor>ga244c43ecf86cbb7463c21306f5429c61</anchor>
      <arglist>(T &amp;a, T &amp;b, T &amp;c, T &amp;s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_rotm</name>
    <title>mbs::rotm</title>
    <filename>group__meatballs__rotm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::rotm</name>
      <anchorfile>group__meatballs__rotm.html</anchorfile>
      <anchor>ga8c5282695c5fe712583ad618ab441325</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, std::span&lt; value_t&lt; X &gt; const, 5 &gt; param)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_rotmg</name>
    <title>mbs::rotmg</title>
    <filename>group__meatballs__rotmg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::rotmg</name>
      <anchorfile>group__meatballs__rotmg.html</anchorfile>
      <anchor>ga2961d09ea414a8f3301da82acc4b9c1b</anchor>
      <arglist>(T &amp;d1, T &amp;d2, T &amp;x1, T y1, std::span&lt; T, 5 &gt; param) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_sbmv</name>
    <title>mbs::sbmv</title>
    <filename>group__meatballs__sbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::sbmv</name>
      <anchorfile>group__meatballs__sbmv.html</anchorfile>
      <anchor>ga5195ecba90b3e1a8ce085d0a268aeaf2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_scal</name>
    <title>mbs::scal</title>
    <filename>group__meatballs__scal.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::scal</name>
      <anchorfile>group__meatballs__scal.html</anchorfile>
      <anchor>ga3e690fe1c4d5982f0223591accbabeab</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_size</name>
    <title>mbs::size</title>
    <filename>group__meatballs__size.html</filename>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>mbs::size</name>
      <anchorfile>group__meatballs__size.html</anchorfile>
      <anchor>ga796a61a86a63b0e0790bd081f6e9bb29</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_spmv</name>
    <title>mbs::spmv</title>
    <filename>group__meatballs__spmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::spmv</name>
      <anchorfile>group__meatballs__spmv.html</anchorfile>
      <anchor>gaa29bee650cbd798373b1e2bc2011b99e</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_spr</name>
    <title>mbs::spr</title>
    <filename>group__meatballs__spr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::spr</name>
      <anchorfile>group__meatballs__spr.html</anchorfile>
      <anchor>gafb151af2ef6f395e4e8551beca73b5b6</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_spr2</name>
    <title>mbs::spr2</title>
    <filename>group__meatballs__spr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::spr2</name>
      <anchorfile>group__meatballs__spr2.html</anchorfile>
      <anchor>gad9c2b9fe4da525fb31beece7592e343a</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_stride</name>
    <title>mbs::stride</title>
    <filename>group__meatballs__stride.html</filename>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>mbs::stride</name>
      <anchorfile>group__meatballs__stride.html</anchorfile>
      <anchor>ga5ba58265ac6128d16393c8f4447e873c</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_swap</name>
    <title>mbs::swap</title>
    <filename>group__meatballs__swap.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::swap</name>
      <anchorfile>group__meatballs__swap.html</anchorfile>
      <anchor>ga1da5d314bb2bf5772b5111fc51879b96</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_symm</name>
    <title>mbs::symm</title>
    <filename>group__meatballs__symm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::symm</name>
      <anchorfile>group__meatballs__symm.html</anchorfile>
      <anchor>ga09d715ad8c7b178e84939173c8819d98</anchor>
      <arglist>(value_t&lt; C &gt; alpha, triangle&lt; S, P &gt; const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_symv</name>
    <title>mbs::symv</title>
    <filename>group__meatballs__symv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::symv</name>
      <anchorfile>group__meatballs__symv.html</anchorfile>
      <anchor>ga923b91564fbe64186abb4d9b9eb4c49d</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_syr</name>
    <title>mbs::syr</title>
    <filename>group__meatballs__syr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::syr</name>
      <anchorfile>group__meatballs__syr.html</anchorfile>
      <anchor>ga250b5da8da6ddbd01e82e2a4024a49ed</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_syr2</name>
    <title>mbs::syr2</title>
    <filename>group__meatballs__syr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::syr2</name>
      <anchorfile>group__meatballs__syr2.html</anchorfile>
      <anchor>ga8aabfefed83a33143ebce3665e897207</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_syr2k</name>
    <title>mbs::syr2k</title>
    <filename>group__meatballs__syr2k.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::syr2k</name>
      <anchorfile>group__meatballs__syr2k.html</anchorfile>
      <anchor>ga51c126818e626418bdf532da041ba4dd</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_syrk</name>
    <title>mbs::syrk</title>
    <filename>group__meatballs__syrk.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::syrk</name>
      <anchorfile>group__meatballs__syrk.html</anchorfile>
      <anchor>gafe44a90e8b720218d9ff0e77dbb44529</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_tbmv</name>
    <title>mbs::tbmv</title>
    <filename>group__meatballs__tbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::tbmv</name>
      <anchorfile>group__meatballs__tbmv.html</anchorfile>
      <anchor>ga22df8f120058c5bc4eaeb5b7fde57472</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_tbsv</name>
    <title>mbs::tbsv</title>
    <filename>group__meatballs__tbsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::tbsv</name>
      <anchorfile>group__meatballs__tbsv.html</anchorfile>
      <anchor>gabc5444639ee31cdcc2715ff732a9a8e1</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_tpmv</name>
    <title>mbs::tpmv</title>
    <filename>group__meatballs__tpmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::tpmv</name>
      <anchorfile>group__meatballs__tpmv.html</anchorfile>
      <anchor>ga31ade75bce4a6da4c7a4667f0c23d5c9</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_tpsv</name>
    <title>mbs::tpsv</title>
    <filename>group__meatballs__tpsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::tpsv</name>
      <anchorfile>group__meatballs__tpsv.html</anchorfile>
      <anchor>ga54557887860933953db8a5220dfe7971</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_transpose</name>
    <title>mbs::transpose</title>
    <filename>group__meatballs__transpose.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::transpose</name>
      <anchorfile>group__meatballs__transpose.html</anchorfile>
      <anchor>gacb1522874be28952e8b099a8f185d003</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_trmm</name>
    <title>mbs::trmm</title>
    <filename>group__meatballs__trmm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::trmm</name>
      <anchorfile>group__meatballs__trmm.html</anchorfile>
      <anchor>ga9bc0dd7228681cbb5e9f2cd6052e45a7</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_trmv</name>
    <title>mbs::trmv</title>
    <filename>group__meatballs__trmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::trmv</name>
      <anchorfile>group__meatballs__trmv.html</anchorfile>
      <anchor>ga91b1c00d3ba7ca7c457a6bf2024d392d</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_trsm</name>
    <title>mbs::trsm</title>
    <filename>group__meatballs__trsm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::trsm</name>
      <anchorfile>group__meatballs__trsm.html</anchorfile>
      <anchor>ga30100c0c379bffc911e4bb8d32f5fcdd</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_trsv</name>
    <title>mbs::trsv</title>
    <filename>group__meatballs__trsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::trsv</name>
      <anchorfile>group__meatballs__trsv.html</anchorfile>
      <anchor>ga17bd13454c75e4e649b1e3ae16dd06a5</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_unit_diagonal</name>
    <title>mbs::unit_diagonal</title>
    <filename>group__meatballs__unit__diagonal.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::unit_diagonal</name>
      <anchorfile>group__meatballs__unit__diagonal.html</anchorfile>
      <anchor>gae394ea9fae4a351684431e471ff10f85</anchor>
      <arglist>(triangle&lt; S, P &gt; const &amp;t) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_upper</name>
    <title>mbs::upper</title>
    <filename>group__meatballs__upper.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::upper</name>
      <anchorfile>group__meatballs__upper.html</anchorfile>
      <anchor>gaaeef370c56c6bbe4566e3d7a9e9568ad</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_value_t</name>
    <title>mbs::value_t</title>
    <filename>group__meatballs__value__t.html</filename>
    <member kind="typedef">
      <type>std::remove_const_t&lt; element_t&lt; V &gt; &gt;</type>
      <name>mbs::value_t</name>
      <anchorfile>group__meatballs__value__t.html</anchorfile>
      <anchor>gacdb7a262d090a44dbc78831423a9c434</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>biblio</name>
    <title>Bibliography</title>
    <filename>biblio.html</filename>
    <docanchor file="biblio.html" title="/__w/meatballs/meatballs/doc/biblio.md">md__2____w_2meatballs_2meatballs_2doc_2biblio</docanchor>
  </compound>
  <compound kind="page">
    <name>licence</name>
    <title>License</title>
    <filename>licence.html</filename>
    <docanchor file="licence.html" title="/__w/meatballs/meatballs/doc/licence.md">md__2____w_2meatballs_2meatballs_2doc_2licence</docanchor>
  </compound>
  <compound kind="page">
    <name>math_background</name>
    <title>Mathematical Background</title>
    <filename>math_background.html</filename>
    <docanchor file="math_background.html" title="/__w/meatballs/meatballs/doc/math.md">md__2____w_2meatballs_2meatballs_2doc_2math</docanchor>
    <docanchor file="math_background.html" title="Level 3">math-level3</docanchor>
  </compound>
  <compound kind="page">
    <name>setup</name>
    <title>Installation</title>
    <filename>setup.html</filename>
    <docanchor file="setup.html" title="/__w/meatballs/meatballs/doc/setup.md">md__2____w_2meatballs_2meatballs_2doc_2setup</docanchor>
    <docanchor file="setup.html" title="CPM">setup-cpm</docanchor>
    <docanchor file="setup.html" title="FetchContent">setup-fetchcontent</docanchor>
    <docanchor file="setup.html" title="Git clone">setup-git-clone</docanchor>
    <docanchor file="setup.html" title="CBLAS interface">setup-cblas</docanchor>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>Introduction</title>
    <filename>index.html</filename>
  </compound>
</tagfile>
