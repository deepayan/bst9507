$!  MAKE.COM
$!cc tspack,getche,unit,tsproutines,difference,window,browser/noopt/deb 
$!cc  tssito,models,menus,tsgraf,mle/noopt/deb 
$!bas basgetkey,crand
$!for minabsroot,caus_inv
$xx tspack,tsgraf,unit,difference,tsproutines,basgetkey,mle,window,menus,getche,crand,browser,tssito,models,minabsroot,caus_inv/deb/noopt,imsl/lib
$r tspack
