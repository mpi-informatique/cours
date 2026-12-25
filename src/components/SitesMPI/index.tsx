import Link from "@docusaurus/Link";
import styles from "./styles.module.css";

const sites = [
  { href: "https://mpi-informatique.github.io/exercices/", label: "Banque d'exercices" },
  { href: "https://mpi-informatique.github.io/automates/", label: "Automates" },
  { href: "https://mpi-informatique.github.io/deduction-naturelle/", label: "Déduction naturelle" },
  { href: "https://mpi-informatique.github.io/ocaml/", label: "OCaml" },
  { href: "https://mpi-informatique.github.io/c/", label: "C" },
  { href: "https://mpi-informatique.github.io/sql/", label: "SQL" },
  { href: "https://mpi-informatique.github.io/devoirs/", label: "Devoirs" },
];

export default function SitesMPI(): JSX.Element {
  return (
    <nav className={styles.nav} aria-label="Autres sites MPI">
      {sites.map((site) => (
        <Link key={site.href} className={styles.link} href={site.href}>
          {site.label}
        </Link>
      ))}
    </nav>
  );
}
