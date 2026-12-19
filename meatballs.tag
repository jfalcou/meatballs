<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="class">
    <name>mbs::band_view</name>
    <filename>classmbs_1_1band__view.html</filename>
    <templarg>real T</templarg>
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
      <anchorfile>classmbs_1_1matrix__view_a8030493e33b1b42c87b97a605bc30647.html</anchorfile>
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
      <anchorfile>classmbs_1_1matrix__view_addb2c046dc540236e5adb46108dc2442.html</anchorfile>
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
    <namespace>mbs::cblas</namespace>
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
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga10f03f413610d978d1f96aea9f3a7af1</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>std::remove_const_t&lt; element_t&lt; V &gt; &gt;</type>
      <name>value_t</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gacdb7a262d090a44dbc78831423a9c434</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>diagonal</name>
      <anchorfile>group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html</anchorfile>
      <anchor>ga81581df1f9c58fa9a0d92716f092bf71</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>layout</name>
      <anchorfile>group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html</anchorfile>
      <anchor>ga8b0950f88f276caf8b22c223c4f7f822</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
      <enumvalue file="group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>uplo</name>
      <anchorfile>group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html</anchorfile>
      <anchor>ga4729b8948413ada1ddba228fc07e4789</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html" anchor="gga4729b8948413ada1ddba228fc07e4789a81e073b428b50247daba38531dcf412a">lower</enumvalue>
      <enumvalue file="group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html" anchor="gga4729b8948413ada1ddba228fc07e4789a0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>as_matrix</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga45761b7d1c91abdb20a4e14285e7d946</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>as_vector</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gabf2013d03dc76732509ba9597a271b77</anchor>
      <arglist>(V const &amp;v) noexcept</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>asum</name>
      <anchorfile>group__meatballs__asum_ga2d614cad1e6415bdd871c74074ebcaea.html</anchorfile>
      <anchor>ga2d614cad1e6415bdd871c74074ebcaea</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>axpy</name>
      <anchorfile>group__meatballs__axpy_ga2cb066cf575e752534d93b55167339b2.html</anchorfile>
      <anchor>ga2cb066cf575e752534d93b55167339b2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>band</name>
      <anchorfile>group__meatballs__views_ga6365b9e7f043c13b3a63a06e39fa4930.html</anchorfile>
      <anchor>ga6365b9e7f043c13b3a63a06e39fa4930</anchor>
      <arglist>(M const &amp;storage, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t kl, std::ptrdiff_t ku)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>copy</name>
      <anchorfile>group__meatballs__copy_ga3239f95306a900a457e9a8531cc54a42.html</anchorfile>
      <anchor>ga3239f95306a900a457e9a8531cc54a42</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>data</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gac495ec5d77f9875f180115b904029139</anchor>
      <arglist>(V const &amp;v)</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>dot</name>
      <anchorfile>group__meatballs__dot_ga4663d58fa296f9985e3398627ca045f6.html</anchorfile>
      <anchor>ga4663d58fa296f9985e3398627ca045f6</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dsdot</name>
      <anchorfile>group__meatballs__dsdot_gab27a6f7330339afe49ae22abf8348303.html</anchorfile>
      <anchor>gab27a6f7330339afe49ae22abf8348303</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gbmv</name>
      <anchorfile>group__meatballs__gbmv_gae7b3dd2c1031fad8344c0308140a5195.html</anchorfile>
      <anchor>gae7b3dd2c1031fad8344c0308140a5195</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, band_view&lt; S &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gemm</name>
      <anchorfile>group__meatballs__gemm_ga859b016b3bc545336133b57bf9e52c80.html</anchorfile>
      <anchor>ga859b016b3bc545336133b57bf9e52c80</anchor>
      <arglist>(value_t&lt; C &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gemv</name>
      <anchorfile>group__meatballs__gemv_ga5a228d28fd7fde79eb0e20536480093c.html</anchorfile>
      <anchor>ga5a228d28fd7fde79eb0e20536480093c</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, M const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ger</name>
      <anchorfile>group__meatballs__ger_ga8160c036a2e048e2bd9425e26ab8b030.html</anchorfile>
      <anchor>ga8160c036a2e048e2bd9425e26ab8b030</anchor>
      <arglist>(value_t&lt; M &gt; alpha, X const &amp;x, Y const &amp;y, M const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>std::ptrdiff_t</type>
      <name>iamax</name>
      <anchorfile>group__meatballs__iamax_gaec6f420392bec52f9fba74ca055a779a.html</anchorfile>
      <anchor>gaec6f420392bec52f9fba74ca055a779a</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>lower</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga7758467448cdb32ed5512dccd00b2136</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>nrm2</name>
      <anchorfile>group__meatballs__nrm2_ga862079d5a6e810514d212427af2212ef.html</anchorfile>
      <anchor>ga862079d5a6e810514d212427af2212ef</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>packed</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga0db10bf60d1d6369106ef40fd3adf289</anchor>
      <arglist>(T *data, std::ptrdiff_t n, layout order=layout::col_major)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rot</name>
      <anchorfile>group__meatballs__rot_ga31848e819d19fb23ce731c32224f8457.html</anchorfile>
      <anchor>ga31848e819d19fb23ce731c32224f8457</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, value_t&lt; X &gt; c, value_t&lt; X &gt; s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotg</name>
      <anchorfile>group__meatballs__rotg_ga244c43ecf86cbb7463c21306f5429c61.html</anchorfile>
      <anchor>ga244c43ecf86cbb7463c21306f5429c61</anchor>
      <arglist>(T &amp;a, T &amp;b, T &amp;c, T &amp;s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotm</name>
      <anchorfile>group__meatballs__rotm_ga8c5282695c5fe712583ad618ab441325.html</anchorfile>
      <anchor>ga8c5282695c5fe712583ad618ab441325</anchor>
      <arglist>(X const &amp;x, Y const &amp;y, std::span&lt; value_t&lt; X &gt; const, 5 &gt; param)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>rotmg</name>
      <anchorfile>group__meatballs__rotmg_ga2961d09ea414a8f3301da82acc4b9c1b.html</anchorfile>
      <anchor>ga2961d09ea414a8f3301da82acc4b9c1b</anchor>
      <arglist>(T &amp;d1, T &amp;d2, T &amp;x1, T y1, std::span&lt; T, 5 &gt; param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sbmv</name>
      <anchorfile>group__meatballs__sbmv_ga5195ecba90b3e1a8ce085d0a268aeaf2.html</anchorfile>
      <anchor>ga5195ecba90b3e1a8ce085d0a268aeaf2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>scal</name>
      <anchorfile>group__meatballs__scal_ga3e690fe1c4d5982f0223591accbabeab.html</anchorfile>
      <anchor>ga3e690fe1c4d5982f0223591accbabeab</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>size</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga796a61a86a63b0e0790bd081f6e9bb29</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spmv</name>
      <anchorfile>group__meatballs__spmv_gaa29bee650cbd798373b1e2bc2011b99e.html</anchorfile>
      <anchor>gaa29bee650cbd798373b1e2bc2011b99e</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spr</name>
      <anchorfile>group__meatballs__spr_gafb151af2ef6f395e4e8551beca73b5b6.html</anchorfile>
      <anchor>gafb151af2ef6f395e4e8551beca73b5b6</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>spr2</name>
      <anchorfile>group__meatballs__spr2_gad9c2b9fe4da525fb31beece7592e343a.html</anchorfile>
      <anchor>gad9c2b9fe4da525fb31beece7592e343a</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>stride</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga5ba58265ac6128d16393c8f4447e873c</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>group__meatballs__swap_ga1da5d314bb2bf5772b5111fc51879b96.html</anchorfile>
      <anchor>ga1da5d314bb2bf5772b5111fc51879b96</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>symm</name>
      <anchorfile>group__meatballs__symm_ga09d715ad8c7b178e84939173c8819d98.html</anchorfile>
      <anchor>ga09d715ad8c7b178e84939173c8819d98</anchor>
      <arglist>(value_t&lt; C &gt; alpha, triangle&lt; S, P &gt; const &amp;a, B const &amp;b, value_t&lt; C &gt; beta, C const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>symv</name>
      <anchorfile>group__meatballs__symv_ga923b91564fbe64186abb4d9b9eb4c49d.html</anchorfile>
      <anchor>ga923b91564fbe64186abb4d9b9eb4c49d</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, triangle&lt; S, P &gt; const &amp;a, X const &amp;x, value_t&lt; Y &gt; beta, Y const &amp;y)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr</name>
      <anchorfile>group__meatballs__syr_ga250b5da8da6ddbd01e82e2a4024a49ed.html</anchorfile>
      <anchor>ga250b5da8da6ddbd01e82e2a4024a49ed</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr2</name>
      <anchorfile>group__meatballs__syr2_ga8aabfefed83a33143ebce3665e897207.html</anchorfile>
      <anchor>ga8aabfefed83a33143ebce3665e897207</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syr2k</name>
      <anchorfile>group__meatballs__syr2k_ga51c126818e626418bdf532da041ba4dd.html</anchorfile>
      <anchor>ga51c126818e626418bdf532da041ba4dd</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, B const &amp;b, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>syrk</name>
      <anchorfile>group__meatballs__syrk_gafe44a90e8b720218d9ff0e77dbb44529.html</anchorfile>
      <anchor>gafe44a90e8b720218d9ff0e77dbb44529</anchor>
      <arglist>(value_t&lt; A &gt; alpha, A const &amp;a, value_t&lt; A &gt; beta, triangle&lt; S, P &gt; const &amp;c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tbmv</name>
      <anchorfile>group__meatballs__tbmv_ga22df8f120058c5bc4eaeb5b7fde57472.html</anchorfile>
      <anchor>ga22df8f120058c5bc4eaeb5b7fde57472</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tbsv</name>
      <anchorfile>group__meatballs__tbsv_gabc5444639ee31cdcc2715ff732a9a8e1.html</anchorfile>
      <anchor>gabc5444639ee31cdcc2715ff732a9a8e1</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tpmv</name>
      <anchorfile>group__meatballs__tpmv_ga31ade75bce4a6da4c7a4667f0c23d5c9.html</anchorfile>
      <anchor>ga31ade75bce4a6da4c7a4667f0c23d5c9</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>tpsv</name>
      <anchorfile>group__meatballs__tpsv_ga54557887860933953db8a5220dfe7971.html</anchorfile>
      <anchor>ga54557887860933953db8a5220dfe7971</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga1f9bde9b1692a83c3bd4705db218b2a9</anchor>
      <arglist>(band_view&lt; T &gt; const &amp;b) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gacb1522874be28952e8b099a8f185d003</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga91216ece7ec5c56c9590ad2551cb230b</anchor>
      <arglist>(packed_view&lt; T &gt; const &amp;p) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>transpose</name>
      <anchorfile>group__meatballs__views_ga9db2f64ab7e18e215b226ca840c518e1.html</anchorfile>
      <anchor>ga9db2f64ab7e18e215b226ca840c518e1</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;t) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trmm</name>
      <anchorfile>group__meatballs__trmm_ga9bc0dd7228681cbb5e9f2cd6052e45a7.html</anchorfile>
      <anchor>ga9bc0dd7228681cbb5e9f2cd6052e45a7</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trmv</name>
      <anchorfile>group__meatballs__trmv_ga91b1c00d3ba7ca7c457a6bf2024d392d.html</anchorfile>
      <anchor>ga91b1c00d3ba7ca7c457a6bf2024d392d</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trsm</name>
      <anchorfile>group__meatballs__trsm_ga30100c0c379bffc911e4bb8d32f5fcdd.html</anchorfile>
      <anchor>ga30100c0c379bffc911e4bb8d32f5fcdd</anchor>
      <arglist>(value_t&lt; B &gt; alpha, triangle&lt; S, P, D &gt; const &amp;a, B const &amp;b)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>trsv</name>
      <anchorfile>group__meatballs__trsv_ga17bd13454c75e4e649b1e3ae16dd06a5.html</anchorfile>
      <anchor>ga17bd13454c75e4e649b1e3ae16dd06a5</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>unit_diagonal</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gae394ea9fae4a351684431e471ff10f85</anchor>
      <arglist>(triangle&lt; S, P &gt; const &amp;t) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>upper</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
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
    <name>mbs::cblas</name>
    <filename>namespacembs_1_1cblas.html</filename>
    <member kind="enumeration">
      <type></type>
      <name>diag</name>
      <anchorfile>group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html</anchorfile>
      <anchor>gae0bd9239c3b383aa77f6e0a167ba568b</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html" anchor="ggae0bd9239c3b383aa77f6e0a167ba568ba5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html" anchor="ggae0bd9239c3b383aa77f6e0a167ba568ba3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>order</name>
      <anchorfile>group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html</anchorfile>
      <anchor>gac58c3b0b3865dbbb97f8509852d323b5</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html" anchor="ggac58c3b0b3865dbbb97f8509852d323b5a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
      <enumvalue file="group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html" anchor="ggac58c3b0b3865dbbb97f8509852d323b5a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>side</name>
      <anchorfile>group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html</anchorfile>
      <anchor>gac0b93dd602dc67ad14b00eeb03279fe4</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html" anchor="ggac0b93dd602dc67ad14b00eeb03279fe4a811882fecd5c7618d7099ebbd39ea254">left</enumvalue>
      <enumvalue file="group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html" anchor="ggac0b93dd602dc67ad14b00eeb03279fe4a7c4f29407893c334a6cb7a87bf045c0d">right</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>transpose</name>
      <anchorfile>group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html</anchorfile>
      <anchor>gaafe3ba9e4f97566493f10ab7318e9807</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a76659c0424cb9f2555bc14e7d947db13">no_trans</enumvalue>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a4738019ef434f24099319565cd5185e5">trans</enumvalue>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a933827ba6a094d7c4cdfb2eb10c7425a">conj_trans</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>uplo</name>
      <anchorfile>group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html</anchorfile>
      <anchor>gae32d416c2f8041009aac7b7e04745c0d</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html" anchor="ggae32d416c2f8041009aac7b7e04745c0da0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
      <enumvalue file="group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html" anchor="ggae32d416c2f8041009aac7b7e04745c0da81e073b428b50247daba38531dcf412a">lower</enumvalue>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotg</name>
      <anchorfile>group__meatballs__cblas__rotg_ga2d437a1682e01d03da1cb1fff3eca723.html</anchorfile>
      <anchor>ga2d437a1682e01d03da1cb1fff3eca723</anchor>
      <arglist>(float *a, float *b, float *c, float *s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotg</name>
      <anchorfile>group__meatballs__cblas__rotg.html</anchorfile>
      <anchor>gada3a6ced54dd695f2b0ded237be358eb</anchor>
      <arglist>(double *a, double *b, double *c, double *s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg_ga44ecf93781b649a3e9b143bc00c9abec.html</anchorfile>
      <anchor>ga44ecf93781b649a3e9b143bc00c9abec</anchor>
      <arglist>(float *d1, float *d2, float *x1, float y1, float *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg.html</anchorfile>
      <anchor>ga40dd5841b5d9857dc4a211870ca1f630</anchor>
      <arglist>(double *d1, double *d2, double *x1, double y1, double *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srot</name>
      <anchorfile>group__meatballs__cblas__rot_ga2286547f5b5e2d22cb28aeb8873edf6a.html</anchorfile>
      <anchor>ga2286547f5b5e2d22cb28aeb8873edf6a</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float c, float s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drot</name>
      <anchorfile>group__meatballs__cblas__rot.html</anchorfile>
      <anchor>ga6e4f774696ca124b7514d1ac963ea935</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double c, double s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotm</name>
      <anchorfile>group__meatballs__cblas__rotm_gaed73de4b5f39d7c0642de1effc739bec.html</anchorfile>
      <anchor>gaed73de4b5f39d7c0642de1effc739bec</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float const *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotm</name>
      <anchorfile>group__meatballs__cblas__rotm.html</anchorfile>
      <anchor>ga892bd42b83be9ec495aba0b9eb5d92b1</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double const *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sswap</name>
      <anchorfile>group__meatballs__cblas__swap_gafc24685cb0877977d840fe657f214210.html</anchorfile>
      <anchor>gafc24685cb0877977d840fe657f214210</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dswap</name>
      <anchorfile>group__meatballs__cblas__swap.html</anchorfile>
      <anchor>gad03fc8d6e413190c0eb9561e7764d84c</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sscal</name>
      <anchorfile>group__meatballs__cblas__scal_gafc5199b9167ad5558e186cd2bc2a5a76.html</anchorfile>
      <anchor>gafc5199b9167ad5558e186cd2bc2a5a76</anchor>
      <arglist>(int n, float alpha, float *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dscal</name>
      <anchorfile>group__meatballs__cblas__scal.html</anchorfile>
      <anchor>ga86a7ba0088e67cf92a5d410856411333</anchor>
      <arglist>(int n, double alpha, double *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>scopy</name>
      <anchorfile>group__meatballs__cblas__copy_gadef200e58af55e606a3e38a946150771.html</anchorfile>
      <anchor>gadef200e58af55e606a3e38a946150771</anchor>
      <arglist>(int n, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dcopy</name>
      <anchorfile>group__meatballs__cblas__copy.html</anchorfile>
      <anchor>gae3051f49dc1ed77228620bbe88ae264a</anchor>
      <arglist>(int n, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>saxpy</name>
      <anchorfile>group__meatballs__cblas__axpy_gac1ed2f1e71a2124b89ca5bb98a91289c.html</anchorfile>
      <anchor>gac1ed2f1e71a2124b89ca5bb98a91289c</anchor>
      <arglist>(int n, float alpha, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>daxpy</name>
      <anchorfile>group__meatballs__cblas__axpy.html</anchorfile>
      <anchor>ga33604e0d492ee380382b0d70056f50de</anchor>
      <arglist>(int n, double alpha, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>sdot</name>
      <anchorfile>group__meatballs__cblas__dot_ga8ae2b89c935ffeb72a95f834de710cb2.html</anchorfile>
      <anchor>ga8ae2b89c935ffeb72a95f834de710cb2</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ddot</name>
      <anchorfile>group__meatballs__cblas__dot.html</anchorfile>
      <anchor>ga4dac4e6965664536154baf690ba92142</anchor>
      <arglist>(int n, double const *x, int incx, double const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>snrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2_ga98e613a066e190fde9a0beb0faa8410c.html</anchorfile>
      <anchor>ga98e613a066e190fde9a0beb0faa8410c</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dnrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2.html</anchorfile>
      <anchor>gaa1b9ad103a8b305cf8576577a5142970</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>sasum</name>
      <anchorfile>group__meatballs__cblas__asum_gab99009905ec22572c724a18b0476e400.html</anchorfile>
      <anchor>gab99009905ec22572c724a18b0476e400</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dasum</name>
      <anchorfile>group__meatballs__cblas__asum.html</anchorfile>
      <anchor>gac9885ee45b8bcc4490b49c5768210044</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgemv</name>
      <anchorfile>group__meatballs__cblas__gemv_gac094a60f66e90df657510ccc7c40c4de.html</anchorfile>
      <anchor>gac094a60f66e90df657510ccc7c40c4de</anchor>
      <arglist>(order o, transpose t, int m, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgemv</name>
      <anchorfile>group__meatballs__cblas__gemv.html</anchorfile>
      <anchor>gaec0440cbad9c54b92b04c6cf0a77b48c</anchor>
      <arglist>(order o, transpose t, int m, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv_ga5adca84f6a96222b1f2a6789d05ab6d5.html</anchorfile>
      <anchor>ga5adca84f6a96222b1f2a6789d05ab6d5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv.html</anchorfile>
      <anchor>ga5fabe637a1f04100035eb468bdfcb1e5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssymv</name>
      <anchorfile>group__meatballs__cblas__symv_gaaaf93de8cee2953a9a8796c6b9801362.html</anchorfile>
      <anchor>gaaaf93de8cee2953a9a8796c6b9801362</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsymv</name>
      <anchorfile>group__meatballs__cblas__symv.html</anchorfile>
      <anchor>ga1c0d0c44fe57f462a656ed2aa48451b6</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv_gabfc4f7e3ca32051b054b00afd7d9c65f.html</anchorfile>
      <anchor>gabfc4f7e3ca32051b054b00afd7d9c65f</anchor>
      <arglist>(order o, uplo u, int n, int k, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv.html</anchorfile>
      <anchor>ga193ef415205f710140a856681ff83789</anchor>
      <arglist>(order o, uplo u, int n, int k, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspmv</name>
      <anchorfile>group__meatballs__cblas__spmv_ga0e98f7788d36c6e0694db95791066024.html</anchorfile>
      <anchor>ga0e98f7788d36c6e0694db95791066024</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *ap, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspmv</name>
      <anchorfile>group__meatballs__cblas__spmv.html</anchorfile>
      <anchor>ga1424ea260e530ec9879c555a2b10f3b9</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *ap, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strmv</name>
      <anchorfile>group__meatballs__cblas__trmv_gae8cdcadd067667c71964af8266732b5f.html</anchorfile>
      <anchor>gae8cdcadd067667c71964af8266732b5f</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrmv</name>
      <anchorfile>group__meatballs__cblas__trmv.html</anchorfile>
      <anchor>gacd76165e68d77315e254d9cf709c3fc8</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv_gae0fcacc3995a0123626803cb8e30c917.html</anchorfile>
      <anchor>gae0fcacc3995a0123626803cb8e30c917</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv.html</anchorfile>
      <anchor>gae444a784a525a07d5deb304f2fb0c359</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv_gabcd8dc0a1775a7ff0c25ebf1b8297959.html</anchorfile>
      <anchor>gabcd8dc0a1775a7ff0c25ebf1b8297959</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv.html</anchorfile>
      <anchor>ga83f9e58ec6540c097a84a20f3d6e50b3</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strsv</name>
      <anchorfile>group__meatballs__cblas__trsv_ga7cb301723d38a8542e984ba40fcc5593.html</anchorfile>
      <anchor>ga7cb301723d38a8542e984ba40fcc5593</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrsv</name>
      <anchorfile>group__meatballs__cblas__trsv.html</anchorfile>
      <anchor>ga86741d9a0280466edca046a155589e28</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv_ga95d1d26631b1dd995d8c7257150876ba.html</anchorfile>
      <anchor>ga95d1d26631b1dd995d8c7257150876ba</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv.html</anchorfile>
      <anchor>ga8be479146fa7371aaa5ddcb0e711f905</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv_ga3956e055ddbc1a2ae0b2f6e4d34165b9.html</anchorfile>
      <anchor>ga3956e055ddbc1a2ae0b2f6e4d34165b9</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv.html</anchorfile>
      <anchor>ga8c46deccb72d4ad13b5b597d5cdcbcc2</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sger</name>
      <anchorfile>group__meatballs__cblas__ger_gaa3b7771b8aa4508776f4ae23a523e4c2.html</anchorfile>
      <anchor>gaa3b7771b8aa4508776f4ae23a523e4c2</anchor>
      <arglist>(order o, int m, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dger</name>
      <anchorfile>group__meatballs__cblas__ger.html</anchorfile>
      <anchor>gac9314dd95133c58c031600412a691369</anchor>
      <arglist>(order o, int m, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr</name>
      <anchorfile>group__meatballs__cblas__syr_ga0414b625c38c8ef8d8797abe6788f5e5.html</anchorfile>
      <anchor>ga0414b625c38c8ef8d8797abe6788f5e5</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr</name>
      <anchorfile>group__meatballs__cblas__syr.html</anchorfile>
      <anchor>gaee52282bd4a752c0c7ab52d381fcafdb</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspr</name>
      <anchorfile>group__meatballs__cblas__spr_ga4e7112f9f446cedff7a95146fa2b4811.html</anchorfile>
      <anchor>ga4e7112f9f446cedff7a95146fa2b4811</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspr</name>
      <anchorfile>group__meatballs__cblas__spr.html</anchorfile>
      <anchor>gadf3bff80f5e45ead07959287ecc8b45f</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr2</name>
      <anchorfile>group__meatballs__cblas__syr2_gaae4ef5fce46e7b29ea38fda8ce078667.html</anchorfile>
      <anchor>gaae4ef5fce46e7b29ea38fda8ce078667</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr2</name>
      <anchorfile>group__meatballs__cblas__syr2.html</anchorfile>
      <anchor>ga5fc9d6d615d968e7c338d9a333333944</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspr2</name>
      <anchorfile>group__meatballs__cblas__spr2_ga6c8f0f3f48e9b3ec738256f3522583c1.html</anchorfile>
      <anchor>ga6c8f0f3f48e9b3ec738256f3522583c1</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspr2</name>
      <anchorfile>group__meatballs__cblas__spr2.html</anchorfile>
      <anchor>gac36933a2dd1effb9660c9cc5f2ca5a2e</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *ap)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>isamax</name>
      <anchorfile>group__meatballs__cblas__iamax_ga78cb83f81b733a08e3283b4d4bfe8b30.html</anchorfile>
      <anchor>ga78cb83f81b733a08e3283b4d4bfe8b30</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>idamax</name>
      <anchorfile>group__meatballs__cblas__iamax.html</anchorfile>
      <anchor>ga575dfb999bf6837da1baa835d03c2dfc</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dsdot</name>
      <anchorfile>group__meatballs__cblas__dsdot_gabb81da1873c8b8babcad850dcd449792.html</anchorfile>
      <anchor>gabb81da1873c8b8babcad850dcd449792</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgemm</name>
      <anchorfile>group__meatballs__cblas__gemm_ga31e1f018b89c8fc2cc156156de5f3f5c.html</anchorfile>
      <anchor>ga31e1f018b89c8fc2cc156156de5f3f5c</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgemm</name>
      <anchorfile>group__meatballs__cblas__gemm.html</anchorfile>
      <anchor>gaa583a07db836a404ea5f096d1bb41c60</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssymm</name>
      <anchorfile>group__meatballs__cblas__symm_ga73b491577326335041d4a8f8d64b3905.html</anchorfile>
      <anchor>ga73b491577326335041d4a8f8d64b3905</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsymm</name>
      <anchorfile>group__meatballs__cblas__symm.html</anchorfile>
      <anchor>gaaeefdb41b52e774670108187e58b6666</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyrk</name>
      <anchorfile>group__meatballs__cblas__syrk_ga03a202ba82fd0d83b277f496d264784a.html</anchorfile>
      <anchor>ga03a202ba82fd0d83b277f496d264784a</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyrk</name>
      <anchorfile>group__meatballs__cblas__syrk.html</anchorfile>
      <anchor>ga6d9d7df1ace64b67bb5b49896d0bebf8</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k_ga9bd1e9f6af2e131a9bd14578c700ef20.html</anchorfile>
      <anchor>ga9bd1e9f6af2e131a9bd14578c700ef20</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k.html</anchorfile>
      <anchor>ga6f0e5e63b5db8793b50d2a5589cc8057</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strmm</name>
      <anchorfile>group__meatballs__cblas__trmm_ga61b83c88d5aabb299ee866c51700fd78.html</anchorfile>
      <anchor>ga61b83c88d5aabb299ee866c51700fd78</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrmm</name>
      <anchorfile>group__meatballs__cblas__trmm.html</anchorfile>
      <anchor>ga3ab6aa1aa3b18f45f9db1ae3ff607932</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strsm</name>
      <anchorfile>group__meatballs__cblas__trsm_ga261ab9d57175a9be68fb21a91f143500.html</anchorfile>
      <anchor>ga261ab9d57175a9be68fb21a91f143500</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrsm</name>
      <anchorfile>group__meatballs__cblas__trsm.html</anchorfile>
      <anchor>ga916419c92aea33c44c079529b765d8a3</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotg</name>
      <anchorfile>group__meatballs__cblas__rotg_ga2d437a1682e01d03da1cb1fff3eca723.html</anchorfile>
      <anchor>ga2d437a1682e01d03da1cb1fff3eca723</anchor>
      <arglist>(float *a, float *b, float *c, float *s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotg</name>
      <anchorfile>group__meatballs__cblas__rotg.html</anchorfile>
      <anchor>gada3a6ced54dd695f2b0ded237be358eb</anchor>
      <arglist>(double *a, double *b, double *c, double *s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg_ga44ecf93781b649a3e9b143bc00c9abec.html</anchorfile>
      <anchor>ga44ecf93781b649a3e9b143bc00c9abec</anchor>
      <arglist>(float *d1, float *d2, float *x1, float y1, float *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg.html</anchorfile>
      <anchor>ga40dd5841b5d9857dc4a211870ca1f630</anchor>
      <arglist>(double *d1, double *d2, double *x1, double y1, double *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srot</name>
      <anchorfile>group__meatballs__cblas__rot_ga2286547f5b5e2d22cb28aeb8873edf6a.html</anchorfile>
      <anchor>ga2286547f5b5e2d22cb28aeb8873edf6a</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float c, float s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drot</name>
      <anchorfile>group__meatballs__cblas__rot.html</anchorfile>
      <anchor>ga6e4f774696ca124b7514d1ac963ea935</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double c, double s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>srotm</name>
      <anchorfile>group__meatballs__cblas__rotm_gaed73de4b5f39d7c0642de1effc739bec.html</anchorfile>
      <anchor>gaed73de4b5f39d7c0642de1effc739bec</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float const *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>drotm</name>
      <anchorfile>group__meatballs__cblas__rotm.html</anchorfile>
      <anchor>ga892bd42b83be9ec495aba0b9eb5d92b1</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double const *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sswap</name>
      <anchorfile>group__meatballs__cblas__swap_gafc24685cb0877977d840fe657f214210.html</anchorfile>
      <anchor>gafc24685cb0877977d840fe657f214210</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dswap</name>
      <anchorfile>group__meatballs__cblas__swap.html</anchorfile>
      <anchor>gad03fc8d6e413190c0eb9561e7764d84c</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sscal</name>
      <anchorfile>group__meatballs__cblas__scal_gafc5199b9167ad5558e186cd2bc2a5a76.html</anchorfile>
      <anchor>gafc5199b9167ad5558e186cd2bc2a5a76</anchor>
      <arglist>(int n, float alpha, float *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dscal</name>
      <anchorfile>group__meatballs__cblas__scal.html</anchorfile>
      <anchor>ga86a7ba0088e67cf92a5d410856411333</anchor>
      <arglist>(int n, double alpha, double *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>scopy</name>
      <anchorfile>group__meatballs__cblas__copy_gadef200e58af55e606a3e38a946150771.html</anchorfile>
      <anchor>gadef200e58af55e606a3e38a946150771</anchor>
      <arglist>(int n, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dcopy</name>
      <anchorfile>group__meatballs__cblas__copy.html</anchorfile>
      <anchor>gae3051f49dc1ed77228620bbe88ae264a</anchor>
      <arglist>(int n, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>saxpy</name>
      <anchorfile>group__meatballs__cblas__axpy_gac1ed2f1e71a2124b89ca5bb98a91289c.html</anchorfile>
      <anchor>gac1ed2f1e71a2124b89ca5bb98a91289c</anchor>
      <arglist>(int n, float alpha, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>daxpy</name>
      <anchorfile>group__meatballs__cblas__axpy.html</anchorfile>
      <anchor>ga33604e0d492ee380382b0d70056f50de</anchor>
      <arglist>(int n, double alpha, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>sdot</name>
      <anchorfile>group__meatballs__cblas__dot_ga8ae2b89c935ffeb72a95f834de710cb2.html</anchorfile>
      <anchor>ga8ae2b89c935ffeb72a95f834de710cb2</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ddot</name>
      <anchorfile>group__meatballs__cblas__dot.html</anchorfile>
      <anchor>ga4dac4e6965664536154baf690ba92142</anchor>
      <arglist>(int n, double const *x, int incx, double const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>snrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2_ga98e613a066e190fde9a0beb0faa8410c.html</anchorfile>
      <anchor>ga98e613a066e190fde9a0beb0faa8410c</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dnrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2.html</anchorfile>
      <anchor>gaa1b9ad103a8b305cf8576577a5142970</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>float</type>
      <name>sasum</name>
      <anchorfile>group__meatballs__cblas__asum_gab99009905ec22572c724a18b0476e400.html</anchorfile>
      <anchor>gab99009905ec22572c724a18b0476e400</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dasum</name>
      <anchorfile>group__meatballs__cblas__asum.html</anchorfile>
      <anchor>gac9885ee45b8bcc4490b49c5768210044</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgemv</name>
      <anchorfile>group__meatballs__cblas__gemv_gac094a60f66e90df657510ccc7c40c4de.html</anchorfile>
      <anchor>gac094a60f66e90df657510ccc7c40c4de</anchor>
      <arglist>(order o, transpose t, int m, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgemv</name>
      <anchorfile>group__meatballs__cblas__gemv.html</anchorfile>
      <anchor>gaec0440cbad9c54b92b04c6cf0a77b48c</anchor>
      <arglist>(order o, transpose t, int m, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv_ga5adca84f6a96222b1f2a6789d05ab6d5.html</anchorfile>
      <anchor>ga5adca84f6a96222b1f2a6789d05ab6d5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv.html</anchorfile>
      <anchor>ga5fabe637a1f04100035eb468bdfcb1e5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssymv</name>
      <anchorfile>group__meatballs__cblas__symv_gaaaf93de8cee2953a9a8796c6b9801362.html</anchorfile>
      <anchor>gaaaf93de8cee2953a9a8796c6b9801362</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsymv</name>
      <anchorfile>group__meatballs__cblas__symv.html</anchorfile>
      <anchor>ga1c0d0c44fe57f462a656ed2aa48451b6</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv_gabfc4f7e3ca32051b054b00afd7d9c65f.html</anchorfile>
      <anchor>gabfc4f7e3ca32051b054b00afd7d9c65f</anchor>
      <arglist>(order o, uplo u, int n, int k, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv.html</anchorfile>
      <anchor>ga193ef415205f710140a856681ff83789</anchor>
      <arglist>(order o, uplo u, int n, int k, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspmv</name>
      <anchorfile>group__meatballs__cblas__spmv_ga0e98f7788d36c6e0694db95791066024.html</anchorfile>
      <anchor>ga0e98f7788d36c6e0694db95791066024</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *ap, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspmv</name>
      <anchorfile>group__meatballs__cblas__spmv.html</anchorfile>
      <anchor>ga1424ea260e530ec9879c555a2b10f3b9</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *ap, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strmv</name>
      <anchorfile>group__meatballs__cblas__trmv_gae8cdcadd067667c71964af8266732b5f.html</anchorfile>
      <anchor>gae8cdcadd067667c71964af8266732b5f</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrmv</name>
      <anchorfile>group__meatballs__cblas__trmv.html</anchorfile>
      <anchor>gacd76165e68d77315e254d9cf709c3fc8</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv_gae0fcacc3995a0123626803cb8e30c917.html</anchorfile>
      <anchor>gae0fcacc3995a0123626803cb8e30c917</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv.html</anchorfile>
      <anchor>gae444a784a525a07d5deb304f2fb0c359</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv_gabcd8dc0a1775a7ff0c25ebf1b8297959.html</anchorfile>
      <anchor>gabcd8dc0a1775a7ff0c25ebf1b8297959</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv.html</anchorfile>
      <anchor>ga83f9e58ec6540c097a84a20f3d6e50b3</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strsv</name>
      <anchorfile>group__meatballs__cblas__trsv_ga7cb301723d38a8542e984ba40fcc5593.html</anchorfile>
      <anchor>ga7cb301723d38a8542e984ba40fcc5593</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrsv</name>
      <anchorfile>group__meatballs__cblas__trsv.html</anchorfile>
      <anchor>ga86741d9a0280466edca046a155589e28</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv_ga95d1d26631b1dd995d8c7257150876ba.html</anchorfile>
      <anchor>ga95d1d26631b1dd995d8c7257150876ba</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv.html</anchorfile>
      <anchor>ga8be479146fa7371aaa5ddcb0e711f905</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>stpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv_ga3956e055ddbc1a2ae0b2f6e4d34165b9.html</anchorfile>
      <anchor>ga3956e055ddbc1a2ae0b2f6e4d34165b9</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv.html</anchorfile>
      <anchor>ga8c46deccb72d4ad13b5b597d5cdcbcc2</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sger</name>
      <anchorfile>group__meatballs__cblas__ger_gaa3b7771b8aa4508776f4ae23a523e4c2.html</anchorfile>
      <anchor>gaa3b7771b8aa4508776f4ae23a523e4c2</anchor>
      <arglist>(order o, int m, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dger</name>
      <anchorfile>group__meatballs__cblas__ger.html</anchorfile>
      <anchor>gac9314dd95133c58c031600412a691369</anchor>
      <arglist>(order o, int m, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr</name>
      <anchorfile>group__meatballs__cblas__syr_ga0414b625c38c8ef8d8797abe6788f5e5.html</anchorfile>
      <anchor>ga0414b625c38c8ef8d8797abe6788f5e5</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr</name>
      <anchorfile>group__meatballs__cblas__syr.html</anchorfile>
      <anchor>gaee52282bd4a752c0c7ab52d381fcafdb</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspr</name>
      <anchorfile>group__meatballs__cblas__spr_ga4e7112f9f446cedff7a95146fa2b4811.html</anchorfile>
      <anchor>ga4e7112f9f446cedff7a95146fa2b4811</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspr</name>
      <anchorfile>group__meatballs__cblas__spr.html</anchorfile>
      <anchor>gadf3bff80f5e45ead07959287ecc8b45f</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr2</name>
      <anchorfile>group__meatballs__cblas__syr2_gaae4ef5fce46e7b29ea38fda8ce078667.html</anchorfile>
      <anchor>gaae4ef5fce46e7b29ea38fda8ce078667</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr2</name>
      <anchorfile>group__meatballs__cblas__syr2.html</anchorfile>
      <anchor>ga5fc9d6d615d968e7c338d9a333333944</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sspr2</name>
      <anchorfile>group__meatballs__cblas__spr2_ga6c8f0f3f48e9b3ec738256f3522583c1.html</anchorfile>
      <anchor>ga6c8f0f3f48e9b3ec738256f3522583c1</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dspr2</name>
      <anchorfile>group__meatballs__cblas__spr2.html</anchorfile>
      <anchor>gac36933a2dd1effb9660c9cc5f2ca5a2e</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *ap)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>isamax</name>
      <anchorfile>group__meatballs__cblas__iamax_ga78cb83f81b733a08e3283b4d4bfe8b30.html</anchorfile>
      <anchor>ga78cb83f81b733a08e3283b4d4bfe8b30</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>idamax</name>
      <anchorfile>group__meatballs__cblas__iamax.html</anchorfile>
      <anchor>ga575dfb999bf6837da1baa835d03c2dfc</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>dsdot</name>
      <anchorfile>group__meatballs__cblas__dsdot_gabb81da1873c8b8babcad850dcd449792.html</anchorfile>
      <anchor>gabb81da1873c8b8babcad850dcd449792</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sgemm</name>
      <anchorfile>group__meatballs__cblas__gemm_ga31e1f018b89c8fc2cc156156de5f3f5c.html</anchorfile>
      <anchor>ga31e1f018b89c8fc2cc156156de5f3f5c</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dgemm</name>
      <anchorfile>group__meatballs__cblas__gemm.html</anchorfile>
      <anchor>gaa583a07db836a404ea5f096d1bb41c60</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssymm</name>
      <anchorfile>group__meatballs__cblas__symm_ga73b491577326335041d4a8f8d64b3905.html</anchorfile>
      <anchor>ga73b491577326335041d4a8f8d64b3905</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsymm</name>
      <anchorfile>group__meatballs__cblas__symm.html</anchorfile>
      <anchor>gaaeefdb41b52e774670108187e58b6666</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyrk</name>
      <anchorfile>group__meatballs__cblas__syrk_ga03a202ba82fd0d83b277f496d264784a.html</anchorfile>
      <anchor>ga03a202ba82fd0d83b277f496d264784a</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyrk</name>
      <anchorfile>group__meatballs__cblas__syrk.html</anchorfile>
      <anchor>ga6d9d7df1ace64b67bb5b49896d0bebf8</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ssyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k_ga9bd1e9f6af2e131a9bd14578c700ef20.html</anchorfile>
      <anchor>ga9bd1e9f6af2e131a9bd14578c700ef20</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dsyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k.html</anchorfile>
      <anchor>ga6f0e5e63b5db8793b50d2a5589cc8057</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strmm</name>
      <anchorfile>group__meatballs__cblas__trmm_ga61b83c88d5aabb299ee866c51700fd78.html</anchorfile>
      <anchor>ga61b83c88d5aabb299ee866c51700fd78</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrmm</name>
      <anchorfile>group__meatballs__cblas__trmm.html</anchorfile>
      <anchor>ga3ab6aa1aa3b18f45f9db1ae3ff607932</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>strsm</name>
      <anchorfile>group__meatballs__cblas__trsm_ga261ab9d57175a9be68fb21a91f143500.html</anchorfile>
      <anchor>ga261ab9d57175a9be68fb21a91f143500</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dtrsm</name>
      <anchorfile>group__meatballs__cblas__trsm.html</anchorfile>
      <anchor>ga916419c92aea33c44c079529b765d8a3</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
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
    <member kind="enumeration">
      <type></type>
      <name>mbs::cblas::diag</name>
      <anchorfile>group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html</anchorfile>
      <anchor>gae0bd9239c3b383aa77f6e0a167ba568b</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html" anchor="ggae0bd9239c3b383aa77f6e0a167ba568ba5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__cblas_gae0bd9239c3b383aa77f6e0a167ba568b.html" anchor="ggae0bd9239c3b383aa77f6e0a167ba568ba3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::cblas::order</name>
      <anchorfile>group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html</anchorfile>
      <anchor>gac58c3b0b3865dbbb97f8509852d323b5</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html" anchor="ggac58c3b0b3865dbbb97f8509852d323b5a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
      <enumvalue file="group__meatballs__cblas_gac58c3b0b3865dbbb97f8509852d323b5.html" anchor="ggac58c3b0b3865dbbb97f8509852d323b5a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::cblas::side</name>
      <anchorfile>group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html</anchorfile>
      <anchor>gac0b93dd602dc67ad14b00eeb03279fe4</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html" anchor="ggac0b93dd602dc67ad14b00eeb03279fe4a811882fecd5c7618d7099ebbd39ea254">left</enumvalue>
      <enumvalue file="group__meatballs__cblas_gac0b93dd602dc67ad14b00eeb03279fe4.html" anchor="ggac0b93dd602dc67ad14b00eeb03279fe4a7c4f29407893c334a6cb7a87bf045c0d">right</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::cblas::transpose</name>
      <anchorfile>group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html</anchorfile>
      <anchor>gaafe3ba9e4f97566493f10ab7318e9807</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a76659c0424cb9f2555bc14e7d947db13">no_trans</enumvalue>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a4738019ef434f24099319565cd5185e5">trans</enumvalue>
      <enumvalue file="group__meatballs__cblas_gaafe3ba9e4f97566493f10ab7318e9807.html" anchor="ggaafe3ba9e4f97566493f10ab7318e9807a933827ba6a094d7c4cdfb2eb10c7425a">conj_trans</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::cblas::uplo</name>
      <anchorfile>group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html</anchorfile>
      <anchor>gae32d416c2f8041009aac7b7e04745c0d</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html" anchor="ggae32d416c2f8041009aac7b7e04745c0da0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
      <enumvalue file="group__meatballs__cblas_gae32d416c2f8041009aac7b7e04745c0d.html" anchor="ggae32d416c2f8041009aac7b7e04745c0da81e073b428b50247daba38531dcf412a">lower</enumvalue>
    </member>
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
      <anchorfile>group__meatballs__assert_ga6cd327944543973d0d000e7772d2c6c6.html</anchorfile>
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
      <anchorfile>group__meatballs__assume_gae91ede88ae2d4b22c7755fe1dd0d2a2f.html</anchorfile>
      <anchor>gae91ede88ae2d4b22c7755fe1dd0d2a2f</anchor>
      <arglist>(COND,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_views</name>
    <title>Views and concepts</title>
    <filename>group__meatballs__views.html</filename>
    <concept>mbs::real</concept>
    <concept>mbs::strided_matrix</concept>
    <concept>mbs::strided_vector</concept>
    <concept>mbs::writable_matrix</concept>
    <concept>mbs::writable_vector</concept>
    <class kind="class">mbs::band_view</class>
    <class kind="class">mbs::matrix_view</class>
    <class kind="class">mbs::packed_view</class>
    <class kind="struct">mbs::triangle</class>
    <class kind="class">mbs::vector_view</class>
    <class kind="struct">mbs::view_traits</class>
    <member kind="typedef">
      <type>typename view_traits&lt; std::remove_cvref_t&lt; V &gt; &gt;::value_type</type>
      <name>mbs::element_t</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga10f03f413610d978d1f96aea9f3a7af1</anchor>
      <arglist></arglist>
    </member>
    <member kind="typedef">
      <type>std::remove_const_t&lt; element_t&lt; V &gt; &gt;</type>
      <name>mbs::value_t</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gacdb7a262d090a44dbc78831423a9c434</anchor>
      <arglist></arglist>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::diagonal</name>
      <anchorfile>group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html</anchorfile>
      <anchor>ga81581df1f9c58fa9a0d92716f092bf71</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a5cc4a5505c43b91e6641b49f9e2ca76b">non_unit</enumvalue>
      <enumvalue file="group__meatballs__views_ga81581df1f9c58fa9a0d92716f092bf71.html" anchor="gga81581df1f9c58fa9a0d92716f092bf71a3e34bdebd9bd5edda27e8728904a2552">unit</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::layout</name>
      <anchorfile>group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html</anchorfile>
      <anchor>ga8b0950f88f276caf8b22c223c4f7f822</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a55e5bef9f48cf4e944a16a034eac0704">col_major</enumvalue>
      <enumvalue file="group__meatballs__views_ga8b0950f88f276caf8b22c223c4f7f822.html" anchor="gga8b0950f88f276caf8b22c223c4f7f822a641fabb8e5e7d1d0333e2c9c384f959c">row_major</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>mbs::uplo</name>
      <anchorfile>group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html</anchorfile>
      <anchor>ga4729b8948413ada1ddba228fc07e4789</anchor>
      <arglist></arglist>
      <enumvalue file="group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html" anchor="gga4729b8948413ada1ddba228fc07e4789a81e073b428b50247daba38531dcf412a">lower</enumvalue>
      <enumvalue file="group__meatballs__views_ga4729b8948413ada1ddba228fc07e4789.html" anchor="gga4729b8948413ada1ddba228fc07e4789a0122b4c2c01ee1c698ecc309d2b8eb5a">upper</enumvalue>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::as_matrix</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga45761b7d1c91abdb20a4e14285e7d946</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::as_vector</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gabf2013d03dc76732509ba9597a271b77</anchor>
      <arglist>(V const &amp;v) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::band</name>
      <anchorfile>group__meatballs__views_ga6365b9e7f043c13b3a63a06e39fa4930.html</anchorfile>
      <anchor>ga6365b9e7f043c13b3a63a06e39fa4930</anchor>
      <arglist>(M const &amp;storage, std::ptrdiff_t rows, std::ptrdiff_t cols, std::ptrdiff_t kl, std::ptrdiff_t ku)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::data</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gac495ec5d77f9875f180115b904029139</anchor>
      <arglist>(V const &amp;v)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::lower</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga7758467448cdb32ed5512dccd00b2136</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::packed</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga0db10bf60d1d6369106ef40fd3adf289</anchor>
      <arglist>(T *data, std::ptrdiff_t n, layout order=layout::col_major)</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>mbs::size</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga796a61a86a63b0e0790bd081f6e9bb29</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>constexpr std::ptrdiff_t</type>
      <name>mbs::stride</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga5ba58265ac6128d16393c8f4447e873c</anchor>
      <arglist>(V const &amp;v, int d=0)</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga1f9bde9b1692a83c3bd4705db218b2a9</anchor>
      <arglist>(band_view&lt; T &gt; const &amp;b) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gacb1522874be28952e8b099a8f185d003</anchor>
      <arglist>(M const &amp;m) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::transpose</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>ga91216ece7ec5c56c9590ad2551cb230b</anchor>
      <arglist>(packed_view&lt; T &gt; const &amp;p) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::transpose</name>
      <anchorfile>group__meatballs__views_ga9db2f64ab7e18e215b226ca840c518e1.html</anchorfile>
      <anchor>ga9db2f64ab7e18e215b226ca840c518e1</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;t) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::unit_diagonal</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gae394ea9fae4a351684431e471ff10f85</anchor>
      <arglist>(triangle&lt; S, P &gt; const &amp;t) noexcept</arglist>
    </member>
    <member kind="function">
      <type>constexpr auto</type>
      <name>mbs::upper</name>
      <anchorfile>group__meatballs__views.html</anchorfile>
      <anchor>gaaeef370c56c6bbe4566e3d7a9e9568ad</anchor>
      <arglist>(S const &amp;s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_asum</name>
    <title>mbs::asum</title>
    <filename>group__meatballs__asum.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::asum</name>
      <anchorfile>group__meatballs__asum_ga2d614cad1e6415bdd871c74074ebcaea.html</anchorfile>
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
      <anchorfile>group__meatballs__axpy_ga2cb066cf575e752534d93b55167339b2.html</anchorfile>
      <anchor>ga2cb066cf575e752534d93b55167339b2</anchor>
      <arglist>(value_t&lt; Y &gt; alpha, X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_dsdot</name>
    <title>mbs::cblas::dsdot</title>
    <filename>group__meatballs__cblas__dsdot.html</filename>
    <member kind="function">
      <type>double</type>
      <name>mbs::cblas::dsdot</name>
      <anchorfile>group__meatballs__cblas__dsdot_gabb81da1873c8b8babcad850dcd449792.html</anchorfile>
      <anchor>gabb81da1873c8b8babcad850dcd449792</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_iamax</name>
    <title>mbs::cblas::isamax, mbs::cblas::idamax</title>
    <filename>group__meatballs__cblas__iamax.html</filename>
    <member kind="function">
      <type>std::size_t</type>
      <name>mbs::cblas::isamax</name>
      <anchorfile>group__meatballs__cblas__iamax_ga78cb83f81b733a08e3283b4d4bfe8b30.html</anchorfile>
      <anchor>ga78cb83f81b733a08e3283b4d4bfe8b30</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>mbs::cblas::idamax</name>
      <anchorfile>group__meatballs__cblas__iamax.html</anchorfile>
      <anchor>ga575dfb999bf6837da1baa835d03c2dfc</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_asum</name>
    <title>mbs::cblas::sasum, mbs::cblas::dasum</title>
    <filename>group__meatballs__cblas__asum.html</filename>
    <member kind="function">
      <type>float</type>
      <name>mbs::cblas::sasum</name>
      <anchorfile>group__meatballs__cblas__asum_gab99009905ec22572c724a18b0476e400.html</anchorfile>
      <anchor>gab99009905ec22572c724a18b0476e400</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>mbs::cblas::dasum</name>
      <anchorfile>group__meatballs__cblas__asum.html</anchorfile>
      <anchor>gac9885ee45b8bcc4490b49c5768210044</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_axpy</name>
    <title>mbs::cblas::saxpy, mbs::cblas::daxpy</title>
    <filename>group__meatballs__cblas__axpy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::saxpy</name>
      <anchorfile>group__meatballs__cblas__axpy_gac1ed2f1e71a2124b89ca5bb98a91289c.html</anchorfile>
      <anchor>gac1ed2f1e71a2124b89ca5bb98a91289c</anchor>
      <arglist>(int n, float alpha, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::daxpy</name>
      <anchorfile>group__meatballs__cblas__axpy.html</anchorfile>
      <anchor>ga33604e0d492ee380382b0d70056f50de</anchor>
      <arglist>(int n, double alpha, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_copy</name>
    <title>mbs::cblas::scopy, mbs::cblas::dcopy</title>
    <filename>group__meatballs__cblas__copy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::scopy</name>
      <anchorfile>group__meatballs__cblas__copy_gadef200e58af55e606a3e38a946150771.html</anchorfile>
      <anchor>gadef200e58af55e606a3e38a946150771</anchor>
      <arglist>(int n, float const *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dcopy</name>
      <anchorfile>group__meatballs__cblas__copy.html</anchorfile>
      <anchor>gae3051f49dc1ed77228620bbe88ae264a</anchor>
      <arglist>(int n, double const *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_dot</name>
    <title>mbs::cblas::sdot, mbs::cblas::ddot</title>
    <filename>group__meatballs__cblas__dot.html</filename>
    <member kind="function">
      <type>float</type>
      <name>mbs::cblas::sdot</name>
      <anchorfile>group__meatballs__cblas__dot_ga8ae2b89c935ffeb72a95f834de710cb2.html</anchorfile>
      <anchor>ga8ae2b89c935ffeb72a95f834de710cb2</anchor>
      <arglist>(int n, float const *x, int incx, float const *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>mbs::cblas::ddot</name>
      <anchorfile>group__meatballs__cblas__dot.html</anchorfile>
      <anchor>ga4dac4e6965664536154baf690ba92142</anchor>
      <arglist>(int n, double const *x, int incx, double const *y, int incy) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gbmv</name>
    <title>mbs::cblas::sgbmv, mbs::cblas::dgbmv</title>
    <filename>group__meatballs__cblas__gbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv_ga5adca84f6a96222b1f2a6789d05ab6d5.html</anchorfile>
      <anchor>ga5adca84f6a96222b1f2a6789d05ab6d5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dgbmv</name>
      <anchorfile>group__meatballs__cblas__gbmv.html</anchorfile>
      <anchor>ga5fabe637a1f04100035eb468bdfcb1e5</anchor>
      <arglist>(order o, transpose t, int m, int n, int kl, int ku, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gemm</name>
    <title>mbs::cblas::sgemm, mbs::cblas::dgemm</title>
    <filename>group__meatballs__cblas__gemm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sgemm</name>
      <anchorfile>group__meatballs__cblas__gemm_ga31e1f018b89c8fc2cc156156de5f3f5c.html</anchorfile>
      <anchor>ga31e1f018b89c8fc2cc156156de5f3f5c</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dgemm</name>
      <anchorfile>group__meatballs__cblas__gemm.html</anchorfile>
      <anchor>gaa583a07db836a404ea5f096d1bb41c60</anchor>
      <arglist>(order o, transpose transa, transpose transb, int m, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_gemv</name>
    <title>mbs::cblas::sgemv, mbs::cblas::dgemv</title>
    <filename>group__meatballs__cblas__gemv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sgemv</name>
      <anchorfile>group__meatballs__cblas__gemv_gac094a60f66e90df657510ccc7c40c4de.html</anchorfile>
      <anchor>gac094a60f66e90df657510ccc7c40c4de</anchor>
      <arglist>(order o, transpose t, int m, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dgemv</name>
      <anchorfile>group__meatballs__cblas__gemv.html</anchorfile>
      <anchor>gaec0440cbad9c54b92b04c6cf0a77b48c</anchor>
      <arglist>(order o, transpose t, int m, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_ger</name>
    <title>mbs::cblas::sger, mbs::cblas::dger</title>
    <filename>group__meatballs__cblas__ger.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sger</name>
      <anchorfile>group__meatballs__cblas__ger_gaa3b7771b8aa4508776f4ae23a523e4c2.html</anchorfile>
      <anchor>gaa3b7771b8aa4508776f4ae23a523e4c2</anchor>
      <arglist>(order o, int m, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dger</name>
      <anchorfile>group__meatballs__cblas__ger.html</anchorfile>
      <anchor>gac9314dd95133c58c031600412a691369</anchor>
      <arglist>(order o, int m, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_nrm2</name>
    <title>mbs::cblas::snrm2, mbs::cblas::dnrm2</title>
    <filename>group__meatballs__cblas__nrm2.html</filename>
    <member kind="function">
      <type>float</type>
      <name>mbs::cblas::snrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2_ga98e613a066e190fde9a0beb0faa8410c.html</anchorfile>
      <anchor>ga98e613a066e190fde9a0beb0faa8410c</anchor>
      <arglist>(int n, float const *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>mbs::cblas::dnrm2</name>
      <anchorfile>group__meatballs__cblas__nrm2.html</anchorfile>
      <anchor>gaa1b9ad103a8b305cf8576577a5142970</anchor>
      <arglist>(int n, double const *x, int incx) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rot</name>
    <title>mbs::cblas::srot, mbs::cblas::drot</title>
    <filename>group__meatballs__cblas__rot.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::srot</name>
      <anchorfile>group__meatballs__cblas__rot_ga2286547f5b5e2d22cb28aeb8873edf6a.html</anchorfile>
      <anchor>ga2286547f5b5e2d22cb28aeb8873edf6a</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float c, float s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::drot</name>
      <anchorfile>group__meatballs__cblas__rot.html</anchorfile>
      <anchor>ga6e4f774696ca124b7514d1ac963ea935</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double c, double s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotg</name>
    <title>mbs::cblas::srotg, mbs::cblas::drotg</title>
    <filename>group__meatballs__cblas__rotg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::srotg</name>
      <anchorfile>group__meatballs__cblas__rotg_ga2d437a1682e01d03da1cb1fff3eca723.html</anchorfile>
      <anchor>ga2d437a1682e01d03da1cb1fff3eca723</anchor>
      <arglist>(float *a, float *b, float *c, float *s) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::drotg</name>
      <anchorfile>group__meatballs__cblas__rotg.html</anchorfile>
      <anchor>gada3a6ced54dd695f2b0ded237be358eb</anchor>
      <arglist>(double *a, double *b, double *c, double *s) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotm</name>
    <title>mbs::cblas::srotm, mbs::cblas::drotm</title>
    <filename>group__meatballs__cblas__rotm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::srotm</name>
      <anchorfile>group__meatballs__cblas__rotm_gaed73de4b5f39d7c0642de1effc739bec.html</anchorfile>
      <anchor>gaed73de4b5f39d7c0642de1effc739bec</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy, float const *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::drotm</name>
      <anchorfile>group__meatballs__cblas__rotm.html</anchorfile>
      <anchor>ga892bd42b83be9ec495aba0b9eb5d92b1</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy, double const *param) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_rotmg</name>
    <title>mbs::cblas::srotmg, mbs::cblas::drotmg</title>
    <filename>group__meatballs__cblas__rotmg.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::srotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg_ga44ecf93781b649a3e9b143bc00c9abec.html</anchorfile>
      <anchor>ga44ecf93781b649a3e9b143bc00c9abec</anchor>
      <arglist>(float *d1, float *d2, float *x1, float y1, float *param) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::drotmg</name>
      <anchorfile>group__meatballs__cblas__rotmg.html</anchorfile>
      <anchor>ga40dd5841b5d9857dc4a211870ca1f630</anchor>
      <arglist>(double *d1, double *d2, double *x1, double y1, double *param) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_sbmv</name>
    <title>mbs::cblas::ssbmv, mbs::cblas::dsbmv</title>
    <filename>group__meatballs__cblas__sbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv_gabfc4f7e3ca32051b054b00afd7d9c65f.html</anchorfile>
      <anchor>gabfc4f7e3ca32051b054b00afd7d9c65f</anchor>
      <arglist>(order o, uplo u, int n, int k, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsbmv</name>
      <anchorfile>group__meatballs__cblas__sbmv.html</anchorfile>
      <anchor>ga193ef415205f710140a856681ff83789</anchor>
      <arglist>(order o, uplo u, int n, int k, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_scal</name>
    <title>mbs::cblas::sscal, mbs::cblas::dscal</title>
    <filename>group__meatballs__cblas__scal.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sscal</name>
      <anchorfile>group__meatballs__cblas__scal_gafc5199b9167ad5558e186cd2bc2a5a76.html</anchorfile>
      <anchor>gafc5199b9167ad5558e186cd2bc2a5a76</anchor>
      <arglist>(int n, float alpha, float *x, int incx) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dscal</name>
      <anchorfile>group__meatballs__cblas__scal.html</anchorfile>
      <anchor>ga86a7ba0088e67cf92a5d410856411333</anchor>
      <arglist>(int n, double alpha, double *x, int incx) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spmv</name>
    <title>mbs::cblas::sspmv, mbs::cblas::dspmv</title>
    <filename>group__meatballs__cblas__spmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sspmv</name>
      <anchorfile>group__meatballs__cblas__spmv_ga0e98f7788d36c6e0694db95791066024.html</anchorfile>
      <anchor>ga0e98f7788d36c6e0694db95791066024</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *ap, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dspmv</name>
      <anchorfile>group__meatballs__cblas__spmv.html</anchorfile>
      <anchor>ga1424ea260e530ec9879c555a2b10f3b9</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *ap, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spr</name>
    <title>mbs::cblas::sspr, mbs::cblas::dspr</title>
    <filename>group__meatballs__cblas__spr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sspr</name>
      <anchorfile>group__meatballs__cblas__spr_ga4e7112f9f446cedff7a95146fa2b4811.html</anchorfile>
      <anchor>ga4e7112f9f446cedff7a95146fa2b4811</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dspr</name>
      <anchorfile>group__meatballs__cblas__spr.html</anchorfile>
      <anchor>gadf3bff80f5e45ead07959287ecc8b45f</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *ap)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_spr2</name>
    <title>mbs::cblas::sspr2, mbs::cblas::dspr2</title>
    <filename>group__meatballs__cblas__spr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sspr2</name>
      <anchorfile>group__meatballs__cblas__spr2_ga6c8f0f3f48e9b3ec738256f3522583c1.html</anchorfile>
      <anchor>ga6c8f0f3f48e9b3ec738256f3522583c1</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *ap)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dspr2</name>
      <anchorfile>group__meatballs__cblas__spr2.html</anchorfile>
      <anchor>gac36933a2dd1effb9660c9cc5f2ca5a2e</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *ap)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_swap</name>
    <title>mbs::cblas::sswap, mbs::cblas::dswap</title>
    <filename>group__meatballs__cblas__swap.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::sswap</name>
      <anchorfile>group__meatballs__cblas__swap_gafc24685cb0877977d840fe657f214210.html</anchorfile>
      <anchor>gafc24685cb0877977d840fe657f214210</anchor>
      <arglist>(int n, float *x, int incx, float *y, int incy) noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dswap</name>
      <anchorfile>group__meatballs__cblas__swap.html</anchorfile>
      <anchor>gad03fc8d6e413190c0eb9561e7764d84c</anchor>
      <arglist>(int n, double *x, int incx, double *y, int incy) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_symm</name>
    <title>mbs::cblas::ssymm, mbs::cblas::dsymm</title>
    <filename>group__meatballs__cblas__symm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssymm</name>
      <anchorfile>group__meatballs__cblas__symm_ga73b491577326335041d4a8f8d64b3905.html</anchorfile>
      <anchor>ga73b491577326335041d4a8f8d64b3905</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsymm</name>
      <anchorfile>group__meatballs__cblas__symm.html</anchorfile>
      <anchor>gaaeefdb41b52e774670108187e58b6666</anchor>
      <arglist>(order o, side s, uplo u, int m, int n, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_symv</name>
    <title>mbs::cblas::ssymv, mbs::cblas::dsymv</title>
    <filename>group__meatballs__cblas__symv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssymv</name>
      <anchorfile>group__meatballs__cblas__symv_gaaaf93de8cee2953a9a8796c6b9801362.html</anchorfile>
      <anchor>gaaaf93de8cee2953a9a8796c6b9801362</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *a, int lda, float const *x, int incx, float beta, float *y, int incy)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsymv</name>
      <anchorfile>group__meatballs__cblas__symv.html</anchorfile>
      <anchor>ga1c0d0c44fe57f462a656ed2aa48451b6</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *a, int lda, double const *x, int incx, double beta, double *y, int incy)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr</name>
    <title>mbs::cblas::ssyr, mbs::cblas::dsyr</title>
    <filename>group__meatballs__cblas__syr.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssyr</name>
      <anchorfile>group__meatballs__cblas__syr_ga0414b625c38c8ef8d8797abe6788f5e5.html</anchorfile>
      <anchor>ga0414b625c38c8ef8d8797abe6788f5e5</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsyr</name>
      <anchorfile>group__meatballs__cblas__syr.html</anchorfile>
      <anchor>gaee52282bd4a752c0c7ab52d381fcafdb</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double *a, int lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr2</name>
    <title>mbs::cblas::ssyr2, mbs::cblas::dsyr2</title>
    <filename>group__meatballs__cblas__syr2.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssyr2</name>
      <anchorfile>group__meatballs__cblas__syr2_gaae4ef5fce46e7b29ea38fda8ce078667.html</anchorfile>
      <anchor>gaae4ef5fce46e7b29ea38fda8ce078667</anchor>
      <arglist>(order o, uplo u, int n, float alpha, float const *x, int incx, float const *y, int incy, float *a, int lda)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsyr2</name>
      <anchorfile>group__meatballs__cblas__syr2.html</anchorfile>
      <anchor>ga5fc9d6d615d968e7c338d9a333333944</anchor>
      <arglist>(order o, uplo u, int n, double alpha, double const *x, int incx, double const *y, int incy, double *a, int lda)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syr2k</name>
    <title>mbs::cblas::ssyr2k, mbs::cblas::dsyr2k</title>
    <filename>group__meatballs__cblas__syr2k.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k_ga9bd1e9f6af2e131a9bd14578c700ef20.html</anchorfile>
      <anchor>ga9bd1e9f6af2e131a9bd14578c700ef20</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float const *b, int ldb, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsyr2k</name>
      <anchorfile>group__meatballs__cblas__syr2k.html</anchorfile>
      <anchor>ga6f0e5e63b5db8793b50d2a5589cc8057</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double const *b, int ldb, double beta, double *c, int ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_syrk</name>
    <title>mbs::cblas::ssyrk, mbs::cblas::dsyrk</title>
    <filename>group__meatballs__cblas__syrk.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::ssyrk</name>
      <anchorfile>group__meatballs__cblas__syrk_ga03a202ba82fd0d83b277f496d264784a.html</anchorfile>
      <anchor>ga03a202ba82fd0d83b277f496d264784a</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, float alpha, float const *a, int lda, float beta, float *c, int ldc)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dsyrk</name>
      <anchorfile>group__meatballs__cblas__syrk.html</anchorfile>
      <anchor>ga6d9d7df1ace64b67bb5b49896d0bebf8</anchor>
      <arglist>(order o, uplo u, transpose t, int n, int k, double alpha, double const *a, int lda, double beta, double *c, int ldc)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tbmv</name>
    <title>mbs::cblas::stbmv, mbs::cblas::dtbmv</title>
    <filename>group__meatballs__cblas__tbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::stbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv_gae0fcacc3995a0123626803cb8e30c917.html</anchorfile>
      <anchor>gae0fcacc3995a0123626803cb8e30c917</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtbmv</name>
      <anchorfile>group__meatballs__cblas__tbmv.html</anchorfile>
      <anchor>gae444a784a525a07d5deb304f2fb0c359</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tbsv</name>
    <title>mbs::cblas::stbsv, mbs::cblas::dtbsv</title>
    <filename>group__meatballs__cblas__tbsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::stbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv_ga95d1d26631b1dd995d8c7257150876ba.html</anchorfile>
      <anchor>ga95d1d26631b1dd995d8c7257150876ba</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtbsv</name>
      <anchorfile>group__meatballs__cblas__tbsv.html</anchorfile>
      <anchor>ga8be479146fa7371aaa5ddcb0e711f905</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, int k, double const *a, int lda, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tpmv</name>
    <title>mbs::cblas::stpmv, mbs::cblas::dtpmv</title>
    <filename>group__meatballs__cblas__tpmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::stpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv_gabcd8dc0a1775a7ff0c25ebf1b8297959.html</anchorfile>
      <anchor>gabcd8dc0a1775a7ff0c25ebf1b8297959</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtpmv</name>
      <anchorfile>group__meatballs__cblas__tpmv.html</anchorfile>
      <anchor>ga83f9e58ec6540c097a84a20f3d6e50b3</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_tpsv</name>
    <title>mbs::cblas::stpsv, mbs::cblas::dtpsv</title>
    <filename>group__meatballs__cblas__tpsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::stpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv_ga3956e055ddbc1a2ae0b2f6e4d34165b9.html</anchorfile>
      <anchor>ga3956e055ddbc1a2ae0b2f6e4d34165b9</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *ap, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtpsv</name>
      <anchorfile>group__meatballs__cblas__tpsv.html</anchorfile>
      <anchor>ga8c46deccb72d4ad13b5b597d5cdcbcc2</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *ap, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trmm</name>
    <title>mbs::cblas::strmm, mbs::cblas::dtrmm</title>
    <filename>group__meatballs__cblas__trmm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::strmm</name>
      <anchorfile>group__meatballs__cblas__trmm_ga61b83c88d5aabb299ee866c51700fd78.html</anchorfile>
      <anchor>ga61b83c88d5aabb299ee866c51700fd78</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtrmm</name>
      <anchorfile>group__meatballs__cblas__trmm.html</anchorfile>
      <anchor>ga3ab6aa1aa3b18f45f9db1ae3ff607932</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trmv</name>
    <title>mbs::cblas::strmv, mbs::cblas::dtrmv</title>
    <filename>group__meatballs__cblas__trmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::strmv</name>
      <anchorfile>group__meatballs__cblas__trmv_gae8cdcadd067667c71964af8266732b5f.html</anchorfile>
      <anchor>gae8cdcadd067667c71964af8266732b5f</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtrmv</name>
      <anchorfile>group__meatballs__cblas__trmv.html</anchorfile>
      <anchor>gacd76165e68d77315e254d9cf709c3fc8</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trsm</name>
    <title>mbs::cblas::strsm, mbs::cblas::dtrsm</title>
    <filename>group__meatballs__cblas__trsm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::strsm</name>
      <anchorfile>group__meatballs__cblas__trsm_ga261ab9d57175a9be68fb21a91f143500.html</anchorfile>
      <anchor>ga261ab9d57175a9be68fb21a91f143500</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, float alpha, float const *a, int lda, float *b, int ldb)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtrsm</name>
      <anchorfile>group__meatballs__cblas__trsm.html</anchorfile>
      <anchor>ga916419c92aea33c44c079529b765d8a3</anchor>
      <arglist>(order o, side s, uplo u, transpose t, diag d, int m, int n, double alpha, double const *a, int lda, double *b, int ldb)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_cblas_trsv</name>
    <title>mbs::cblas::strsv, mbs::cblas::dtrsv</title>
    <filename>group__meatballs__cblas__trsv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::strsv</name>
      <anchorfile>group__meatballs__cblas__trsv_ga7cb301723d38a8542e984ba40fcc5593.html</anchorfile>
      <anchor>ga7cb301723d38a8542e984ba40fcc5593</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, float const *a, int lda, float *x, int incx)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>mbs::cblas::dtrsv</name>
      <anchorfile>group__meatballs__cblas__trsv.html</anchorfile>
      <anchor>ga86741d9a0280466edca046a155589e28</anchor>
      <arglist>(order o, uplo u, transpose t, diag d, int n, double const *a, int lda, double *x, int incx)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_copy</name>
    <title>mbs::copy</title>
    <filename>group__meatballs__copy.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::copy</name>
      <anchorfile>group__meatballs__copy_ga3239f95306a900a457e9a8531cc54a42.html</anchorfile>
      <anchor>ga3239f95306a900a457e9a8531cc54a42</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_dot</name>
    <title>mbs::dot</title>
    <filename>group__meatballs__dot.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::dot</name>
      <anchorfile>group__meatballs__dot_ga4663d58fa296f9985e3398627ca045f6.html</anchorfile>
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
      <anchorfile>group__meatballs__dsdot_gab27a6f7330339afe49ae22abf8348303.html</anchorfile>
      <anchor>gab27a6f7330339afe49ae22abf8348303</anchor>
      <arglist>(X const &amp;x, Y const &amp;y)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_gbmv</name>
    <title>mbs::gbmv</title>
    <filename>group__meatballs__gbmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::gbmv</name>
      <anchorfile>group__meatballs__gbmv_gae7b3dd2c1031fad8344c0308140a5195.html</anchorfile>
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
      <anchorfile>group__meatballs__gemm_ga859b016b3bc545336133b57bf9e52c80.html</anchorfile>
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
      <anchorfile>group__meatballs__gemv_ga5a228d28fd7fde79eb0e20536480093c.html</anchorfile>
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
      <anchorfile>group__meatballs__ger_ga8160c036a2e048e2bd9425e26ab8b030.html</anchorfile>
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
      <anchorfile>group__meatballs__iamax_gaec6f420392bec52f9fba74ca055a779a.html</anchorfile>
      <anchor>gaec6f420392bec52f9fba74ca055a779a</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_nrm2</name>
    <title>mbs::nrm2</title>
    <filename>group__meatballs__nrm2.html</filename>
    <member kind="function">
      <type>value_t&lt; X &gt;</type>
      <name>mbs::nrm2</name>
      <anchorfile>group__meatballs__nrm2_ga862079d5a6e810514d212427af2212ef.html</anchorfile>
      <anchor>ga862079d5a6e810514d212427af2212ef</anchor>
      <arglist>(X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_rot</name>
    <title>mbs::rot</title>
    <filename>group__meatballs__rot.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::rot</name>
      <anchorfile>group__meatballs__rot_ga31848e819d19fb23ce731c32224f8457.html</anchorfile>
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
      <anchorfile>group__meatballs__rotg_ga244c43ecf86cbb7463c21306f5429c61.html</anchorfile>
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
      <anchorfile>group__meatballs__rotm_ga8c5282695c5fe712583ad618ab441325.html</anchorfile>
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
      <anchorfile>group__meatballs__rotmg_ga2961d09ea414a8f3301da82acc4b9c1b.html</anchorfile>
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
      <anchorfile>group__meatballs__sbmv_ga5195ecba90b3e1a8ce085d0a268aeaf2.html</anchorfile>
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
      <anchorfile>group__meatballs__scal_ga3e690fe1c4d5982f0223591accbabeab.html</anchorfile>
      <anchor>ga3e690fe1c4d5982f0223591accbabeab</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x) noexcept</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_spmv</name>
    <title>mbs::spmv</title>
    <filename>group__meatballs__spmv.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::spmv</name>
      <anchorfile>group__meatballs__spmv_gaa29bee650cbd798373b1e2bc2011b99e.html</anchorfile>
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
      <anchorfile>group__meatballs__spr_gafb151af2ef6f395e4e8551beca73b5b6.html</anchorfile>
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
      <anchorfile>group__meatballs__spr2_gad9c2b9fe4da525fb31beece7592e343a.html</anchorfile>
      <anchor>gad9c2b9fe4da525fb31beece7592e343a</anchor>
      <arglist>(value_t&lt; X &gt; alpha, X const &amp;x, Y const &amp;y, triangle&lt; S, P &gt; const &amp;a)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_swap</name>
    <title>mbs::swap</title>
    <filename>group__meatballs__swap.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::swap</name>
      <anchorfile>group__meatballs__swap_ga1da5d314bb2bf5772b5111fc51879b96.html</anchorfile>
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
      <anchorfile>group__meatballs__symm_ga09d715ad8c7b178e84939173c8819d98.html</anchorfile>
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
      <anchorfile>group__meatballs__symv_ga923b91564fbe64186abb4d9b9eb4c49d.html</anchorfile>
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
      <anchorfile>group__meatballs__syr_ga250b5da8da6ddbd01e82e2a4024a49ed.html</anchorfile>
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
      <anchorfile>group__meatballs__syr2_ga8aabfefed83a33143ebce3665e897207.html</anchorfile>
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
      <anchorfile>group__meatballs__syr2k_ga51c126818e626418bdf532da041ba4dd.html</anchorfile>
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
      <anchorfile>group__meatballs__syrk_gafe44a90e8b720218d9ff0e77dbb44529.html</anchorfile>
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
      <anchorfile>group__meatballs__tbmv_ga22df8f120058c5bc4eaeb5b7fde57472.html</anchorfile>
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
      <anchorfile>group__meatballs__tbsv_gabc5444639ee31cdcc2715ff732a9a8e1.html</anchorfile>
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
      <anchorfile>group__meatballs__tpmv_ga31ade75bce4a6da4c7a4667f0c23d5c9.html</anchorfile>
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
      <anchorfile>group__meatballs__tpsv_ga54557887860933953db8a5220dfe7971.html</anchorfile>
      <anchor>ga54557887860933953db8a5220dfe7971</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>meatballs_trmm</name>
    <title>mbs::trmm</title>
    <filename>group__meatballs__trmm.html</filename>
    <member kind="function">
      <type>void</type>
      <name>mbs::trmm</name>
      <anchorfile>group__meatballs__trmm_ga9bc0dd7228681cbb5e9f2cd6052e45a7.html</anchorfile>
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
      <anchorfile>group__meatballs__trmv_ga91b1c00d3ba7ca7c457a6bf2024d392d.html</anchorfile>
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
      <anchorfile>group__meatballs__trsm_ga30100c0c379bffc911e4bb8d32f5fcdd.html</anchorfile>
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
      <anchorfile>group__meatballs__trsv_ga17bd13454c75e4e649b1e3ae16dd06a5.html</anchorfile>
      <anchor>ga17bd13454c75e4e649b1e3ae16dd06a5</anchor>
      <arglist>(triangle&lt; S, P, D &gt; const &amp;a, X const &amp;x)</arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>MEATBALLS</title>
    <filename>index.html</filename>
    <docanchor file="index.html" title="Getting started">start</docanchor>
    <docanchor file="index.html" title="Installing">install</docanchor>
    <docanchor file="index.html" title="Contributors">contributors</docanchor>
  </compound>
</tagfile>
