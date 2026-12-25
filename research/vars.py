import sys
p='mimalloc/src/options.c'; s=open(p).read()
for a in sys.argv[1:]:
    k,v=a.split('=')
    l=[x for x in s.split('\n') if x.startswith('  { ') and 'MI_OPTION' in x and '('+k in x]; assert len(l)==1,(k,l)
    i=l[0].index(','); s=s.replace(l[0],'  { '+v+l[0][i:])
open(p,'w').write(s)
