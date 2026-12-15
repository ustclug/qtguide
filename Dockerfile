FROM docker.io/library/caddy:2-alpine

COPY Caddyfile /etc/caddy/Caddyfile
COPY *.htm *.html *.css *.js /var/www/
COPY QtProjects/ /var/www/QtProjects/
COPY css/ /var/www/css/
COPY extradoc/ /var/www/extradoc/
COPY images/ /var/www/images/
COPY inwin/ /var/www/inwin/
